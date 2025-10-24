#include "usb_protocol.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Hardware-specific USB functions
extern void usb_hw_init(void);
extern int usb_hw_read(uint8_t *buffer, int length);
extern int usb_hw_write(const uint8_t *buffer, int length);

// Initialize USB protocol
void usb_protocol_init(USBProtocol *proto) {
    memset(proto, 0, sizeof(USBProtocol));
    usb_hw_init();
}

// Process incoming USB data
void usb_protocol_update(USBProtocol *proto) {
    // Read available data
    int bytes_read = usb_hw_read(
        proto->rx_buffer + proto->rx_index,
        USB_BUFFER_SIZE - proto->rx_index - 1
    );

    if (bytes_read > 0) {
        proto->rx_index += bytes_read;
        proto->rx_buffer[proto->rx_index] = '\0';

        // Check for complete command (ends with newline)
        char *newline = strchr((char*)proto->rx_buffer, '\n');
        if (newline != NULL) {
            *newline = '\0';  // Null-terminate command
            proto->command_ready = true;

            // Parse and execute command
            char *args[USB_MAX_ARGS];
            uint8_t arg_count;
            CommandType cmd = parse_command((char*)proto->rx_buffer, args, &arg_count);

            // Execute command
            switch (cmd) {
                case CMD_PING:
                    handle_ping(proto);
                    break;

                case CMD_GET_INFO:
                    handle_get_info(proto);
                    break;

                case CMD_LIST:
                    handle_list(proto);
                    break;

                case CMD_GET:
                    if (arg_count >= 1) {
                        uint32_t slot = atoi(args[0]);
                        handle_get(proto, slot);
                    } else {
                        send_error(proto, "GET requires slot argument");
                    }
                    break;

                case CMD_DELETE:
                    if (arg_count >= 1) {
                        uint32_t slot = atoi(args[0]);
                        handle_delete(proto, slot);
                    } else {
                        send_error(proto, "DELETE requires slot argument");
                    }
                    break;

                case CMD_FORMAT:
                    handle_format(proto);
                    break;

                case CMD_GET_BOXES:
                    handle_get_boxes(proto);
                    break;

                default:
                    send_error(proto, "Unknown command");
                    break;
            }

            // Clear buffer for next command
            proto->rx_index = 0;
            proto->command_ready = false;
        }
    }
}

// Parse command string
CommandType parse_command(const char *cmd_str, char *args[], uint8_t *arg_count) {
    char buffer[USB_BUFFER_SIZE];
    strncpy(buffer, cmd_str, USB_BUFFER_SIZE - 1);
    buffer[USB_BUFFER_SIZE - 1] = '\0';

    *arg_count = 0;

    // Parse command and arguments
    char *token = strtok(buffer, " ");
    if (token == NULL) {
        return CMD_UNKNOWN;
    }

    // Determine command type
    CommandType cmd = CMD_UNKNOWN;
    if (strcmp(token, "PING") == 0) {
        cmd = CMD_PING;
    } else if (strcmp(token, "INFO") == 0) {
        cmd = CMD_GET_INFO;
    } else if (strcmp(token, "LIST") == 0) {
        cmd = CMD_LIST;
    } else if (strcmp(token, "GET") == 0) {
        cmd = CMD_GET;
    } else if (strcmp(token, "DELETE") == 0) {
        cmd = CMD_DELETE;
    } else if (strcmp(token, "FORMAT") == 0) {
        cmd = CMD_FORMAT;
    } else if (strcmp(token, "BOXES") == 0) {
        cmd = CMD_GET_BOXES;
    }

    // Parse arguments
    while ((token = strtok(NULL, " ")) != NULL && *arg_count < USB_MAX_ARGS) {
        args[(*arg_count)++] = token;
    }

    return cmd;
}

// Command handlers

void handle_ping(USBProtocol *proto) {
    send_response(proto, "PONG");
}

void handle_get_info(USBProtocol *proto) {
    char buffer[256];
    encode_storage_info_json(buffer, sizeof(buffer));
    send_response(proto, buffer);
}

void handle_list(USBProtocol *proto) {
    uint32_t slots[MAX_STORED_POKEMON];
    uint32_t count = storage_list_pokemon(slots, MAX_STORED_POKEMON);

    char buffer[USB_BUFFER_SIZE];
    int offset = snprintf(buffer, sizeof(buffer), "OK {\"count\":%u,\"slots\":[", count);

    for (uint32_t i = 0; i < count && offset < USB_BUFFER_SIZE - 20; i++) {
        offset += snprintf(buffer + offset, sizeof(buffer) - offset,
                          "%s%u", (i > 0) ? "," : "", slots[i]);
    }

    snprintf(buffer + offset, sizeof(buffer) - offset, "]}\n");
    usb_hw_write((uint8_t*)buffer, strlen(buffer));
}

void handle_get(USBProtocol *proto, uint32_t slot) {
    StoredPokemon pokemon;
    if (!storage_load_pokemon(slot, &pokemon)) {
        send_error(proto, "Pokemon not found");
        return;
    }

    char buffer[512];
    encode_pokemon_json(&pokemon, buffer, sizeof(buffer));
    send_response(proto, buffer);
}

void handle_delete(USBProtocol *proto, uint32_t slot) {
    if (storage_delete_pokemon(slot)) {
        send_response(proto, "Deleted");
    } else {
        send_error(proto, "Delete failed");
    }
}

void handle_format(USBProtocol *proto) {
    if (storage_format()) {
        send_response(proto, "Formatted");
    } else {
        send_error(proto, "Format failed");
    }
}

void handle_get_boxes(USBProtocol *proto) {
    char buffer[USB_BUFFER_SIZE];
    int offset = snprintf(buffer, sizeof(buffer), "OK {\"boxes\":[");

    for (uint32_t i = 0; i < MAX_BOXES && offset < USB_BUFFER_SIZE - 100; i++) {
        StorageBox box;
        if (storage_get_box(i, &box)) {
            offset += snprintf(buffer + offset, sizeof(buffer) - offset,
                             "%s{\"name\":\"%s\",\"pokemon\":[",
                             (i > 0) ? "," : "", box.box_name);

            for (uint32_t j = 0; j < POKEMON_PER_BOX; j++) {
                if (box.pokemon_indices[j] > 0) {
                    offset += snprintf(buffer + offset, sizeof(buffer) - offset,
                                     "%s%u", (j > 0 && box.pokemon_indices[j-1] > 0) ? "," : "",
                                     box.pokemon_indices[j] - 1);
                }
            }

            offset += snprintf(buffer + offset, sizeof(buffer) - offset, "]}");
        }
    }

    snprintf(buffer + offset, sizeof(buffer) - offset, "]}\n");
    usb_hw_write((uint8_t*)buffer, strlen(buffer));
}

// Send response
void send_response(USBProtocol *proto, const char *response) {
    char buffer[USB_BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "OK %s\n", response);
    usb_hw_write((uint8_t*)buffer, strlen(buffer));
}

void send_error(USBProtocol *proto, const char *error) {
    char buffer[USB_BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "ERROR %s\n", error);
    usb_hw_write((uint8_t*)buffer, strlen(buffer));
}

// Encode Pokemon as JSON
void encode_pokemon_json(const StoredPokemon *pokemon, char *buffer, size_t buffer_size) {
    const char *gen_str = (pokemon->generation == GEN_1) ? "1" : "2";

    if (pokemon->generation == GEN_1) {
        snprintf(buffer, buffer_size,
                 "{\"gen\":%s,\"species\":%u,\"level\":%u,\"ot\":\"%s\",\"nickname\":\"%s\","
                 "\"hp\":%u,\"attack\":%u,\"defense\":%u,\"speed\":%u,\"special\":%u,"
                 "\"trainer_id\":%u,\"exp\":%u,\"timestamp\":%u}",
                 gen_str, pokemon->data.gen1.species, pokemon->data.gen1.level,
                 pokemon->ot_name, pokemon->nickname,
                 0, 0, 0, 0, 0,  // Stats not stored in box format
                 pokemon->data.gen1.trainer_id, (unsigned)pokemon->data.gen1.exp,
                 (unsigned)pokemon->timestamp);
    } else {
        snprintf(buffer, buffer_size,
                 "{\"gen\":%s,\"species\":%u,\"level\":%u,\"ot\":\"%s\",\"nickname\":\"%s\","
                 "\"held_item\":%u,\"trainer_id\":%u,\"exp\":%u,\"friendship\":%u,"
                 "\"timestamp\":%u}",
                 gen_str, pokemon->data.gen2.species, pokemon->data.gen2.level,
                 pokemon->ot_name, pokemon->nickname,
                 pokemon->data.gen2.held_item, pokemon->data.gen2.trainer_id,
                 (unsigned)pokemon->data.gen2.exp, pokemon->data.gen2.friendship,
                 (unsigned)pokemon->timestamp);
    }
}

// Encode storage info as JSON
void encode_storage_info_json(char *buffer, size_t buffer_size) {
    StorageMetadata meta;
    storage_get_metadata(&meta);

    snprintf(buffer, buffer_size,
             "{\"version\":%u,\"count\":%u,\"max\":%u,\"device\":\"PokePal\"}",
             (unsigned)meta.version, (unsigned)meta.pokemon_count, MAX_STORED_POKEMON);
}
