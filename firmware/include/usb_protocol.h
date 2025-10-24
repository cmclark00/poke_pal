#ifndef USB_PROTOCOL_H
#define USB_PROTOCOL_H

#include <stdint.h>
#include <stdbool.h>
#include "pokemon_data.h"
#include "storage.h"

// USB Communication Protocol
// Simple text-based protocol for easy debugging and implementation

// Command format: "CMD [args]\n"
// Response format: "OK [data]\n" or "ERROR [message]\n"

#define USB_BUFFER_SIZE 512
#define USB_MAX_ARGS 8

// Command types
typedef enum {
    CMD_UNKNOWN = 0,
    CMD_PING,              // Test connection
    CMD_GET_INFO,          // Get device info (count, version, etc.)
    CMD_LIST,              // List all Pokemon (returns count and slots)
    CMD_GET,               // Get a specific Pokemon by slot
    CMD_DELETE,            // Delete a Pokemon
    CMD_FORMAT,            // Format storage
    CMD_GET_BOXES,         // Get box information
    CMD_SET_BOX,           // Modify a box
} CommandType;

// USB protocol context
typedef struct {
    uint8_t rx_buffer[USB_BUFFER_SIZE];
    uint8_t tx_buffer[USB_BUFFER_SIZE];
    uint16_t rx_index;
    uint16_t tx_index;
    bool command_ready;
} USBProtocol;

// Function prototypes

// Initialize USB protocol
void usb_protocol_init(USBProtocol *proto);

// Process incoming USB data
void usb_protocol_update(USBProtocol *proto);

// Parse a command from the buffer
CommandType parse_command(const char *cmd_str, char *args[], uint8_t *arg_count);

// Command handlers
void handle_ping(USBProtocol *proto);
void handle_get_info(USBProtocol *proto);
void handle_list(USBProtocol *proto);
void handle_get(USBProtocol *proto, uint32_t slot);
void handle_delete(USBProtocol *proto, uint32_t slot);
void handle_format(USBProtocol *proto);
void handle_get_boxes(USBProtocol *proto);

// Send a response
void send_response(USBProtocol *proto, const char *response);
void send_error(USBProtocol *proto, const char *error);

// Helper functions
void encode_pokemon_json(const StoredPokemon *pokemon, char *buffer, size_t buffer_size);
void encode_storage_info_json(char *buffer, size_t buffer_size);

#endif // USB_PROTOCOL_H
