#include "gb_link.h"
#include <string.h>

// Hardware-specific functions (to be implemented for RP2040)
// These will use PIO for accurate timing
extern void gb_link_hw_init(void);
extern uint8_t gb_link_hw_exchange(uint8_t byte);
extern bool gb_link_hw_is_connected(void);

// Initialize the link cable connection
void gb_link_init(LinkConnection *conn) {
    memset(conn, 0, sizeof(LinkConnection));
    conn->state = LINK_STATE_IDLE;
    conn->role = LINK_ROLE_NONE;
    conn->connected = false;

    // Initialize hardware
    gb_link_hw_init();
}

// Reset the link cable connection
void gb_link_reset(LinkConnection *conn) {
    conn->state = LINK_STATE_IDLE;
    conn->role = LINK_ROLE_NONE;
    conn->tx_index = 0;
    conn->rx_index = 0;
    conn->tx_length = 0;
    conn->rx_length = 0;
    memset(conn->tx_buffer, 0, sizeof(conn->tx_buffer));
    memset(conn->rx_buffer, 0, sizeof(conn->rx_buffer));
}

// Exchange a byte (simultaneous send/receive)
uint8_t gb_link_exchange_byte(uint8_t byte) {
    return gb_link_hw_exchange(byte);
}

// Main link cable protocol handler
void gb_link_update(LinkConnection *conn) {
    // Check if Game Boy is connected
    conn->connected = gb_link_hw_is_connected();

    if (!conn->connected) {
        if (conn->state != LINK_STATE_IDLE) {
            gb_link_reset(conn);
        }
        return;
    }

    // Exchange a byte and process based on current state
    uint8_t tx_byte = GB_IDLE_BYTE;

    // Prepare byte to send based on current state
    if (conn->tx_index < conn->tx_length) {
        tx_byte = conn->tx_buffer[conn->tx_index++];
    }

    // Exchange byte
    uint8_t rx_byte = gb_link_exchange_byte(tx_byte);

    // Store received byte
    if (conn->rx_index < sizeof(conn->rx_buffer)) {
        conn->rx_buffer[conn->rx_index++] = rx_byte;
    }

    // Process received byte based on state
    switch (conn->state) {
        case LINK_STATE_IDLE:
            // Wait for connection initiation
            if (rx_byte == GB_ROLE_MASTER || rx_byte == GB_ROLE_SLAVE) {
                handle_role_negotiation(conn, rx_byte);
            }
            break;

        case LINK_STATE_ROLE_NEGOTIATE:
            handle_role_negotiation(conn, rx_byte);
            break;

        case LINK_STATE_SYNC:
            handle_sync(conn, rx_byte);
            break;

        case LINK_STATE_DEST_SELECT:
            handle_dest_selection(conn, rx_byte);
            break;

        case LINK_STATE_TRADE_CENTER_ENTRY:
            handle_trade_center_entry(conn, rx_byte);
            break;

        case LINK_STATE_TRAINER_EXCHANGE:
            handle_trainer_exchange(conn, rx_byte);
            break;

        case LINK_STATE_TRADE_SELECT:
            handle_trade_select(conn, rx_byte);
            break;

        case LINK_STATE_POKEMON_EXCHANGE:
            handle_pokemon_exchange(conn, rx_byte);
            break;

        default:
            break;
    }
}

// Role negotiation handler
void handle_role_negotiation(LinkConnection *conn, uint8_t received) {
    static uint8_t negotiation_step = 0;

    if (negotiation_step == 0) {
        // Game Boy sends master (0x01) or slave (0x02)
        if (received == GB_ROLE_MASTER) {
            // We'll act as slave
            conn->role = LINK_ROLE_SLAVE;
            conn->tx_buffer[0] = GB_ROLE_SLAVE;
            conn->tx_length = 1;
            conn->tx_index = 0;
            negotiation_step = 1;
        } else if (received == GB_ROLE_SLAVE) {
            // We'll act as master
            conn->role = LINK_ROLE_MASTER;
            conn->tx_buffer[0] = GB_ROLE_MASTER;
            conn->tx_length = 1;
            conn->tx_index = 0;
            negotiation_step = 1;
        }
    } else if (negotiation_step == 1) {
        // Exchange two 0x00 bytes
        conn->tx_buffer[0] = GB_IDLE_BYTE;
        conn->tx_buffer[1] = GB_IDLE_BYTE;
        conn->tx_length = 2;
        conn->tx_index = 0;
        negotiation_step = 2;
    } else if (negotiation_step == 2) {
        // Send sync byte
        conn->tx_buffer[0] = GB_SYNC_BYTE;
        conn->tx_length = 1;
        conn->tx_index = 0;
        conn->state = LINK_STATE_SYNC;
        negotiation_step = 0;
    }
}

// Sync handler
void handle_sync(LinkConnection *conn, uint8_t received) {
    if (received == GB_SYNC_BYTE) {
        // Synchronized, move to destination selection
        conn->state = LINK_STATE_DEST_SELECT;
    }
}

// Destination selection handler
void handle_dest_selection(LinkConnection *conn, uint8_t received) {
    // Wait for master to select destination
    if (conn->role == LINK_ROLE_SLAVE) {
        if (received == GB_DEST_TRADE_CENTER) {
            // Master selected Trade Center
            conn->state = LINK_STATE_TRADE_CENTER_ENTRY;
        } else if (received == GB_DEST_CANCEL) {
            // Master cancelled
            gb_link_reset(conn);
        }
    } else {
        // As master, we select Trade Center
        conn->tx_buffer[0] = GB_DEST_TRADE_CENTER;
        conn->tx_length = 1;
        conn->tx_index = 0;
        conn->state = LINK_STATE_TRADE_CENTER_ENTRY;
    }
}

// Trade center entry handler
void handle_trade_center_entry(LinkConnection *conn, uint8_t received) {
    // Wait for both sides to send sync byte
    static bool our_sync_sent = false;
    static bool their_sync_received = false;

    if (!our_sync_sent) {
        conn->tx_buffer[0] = GB_SYNC_BYTE;
        conn->tx_length = 1;
        conn->tx_index = 0;
        our_sync_sent = true;
    }

    if (received == GB_SYNC_BYTE) {
        their_sync_received = true;
    }

    if (our_sync_sent && their_sync_received) {
        // Both ready, move to trainer data exchange
        conn->state = LINK_STATE_TRAINER_EXCHANGE;
        our_sync_sent = false;
        their_sync_received = false;
    }
}

// Trainer data exchange handler (424 bytes)
void handle_trainer_exchange(LinkConnection *conn, uint8_t received) {
    // This is where we exchange the 424-byte trainer data structure
    // For now, this is a placeholder - full implementation will:
    // 1. Send our fake trainer data (empty party or selection screen)
    // 2. Receive their trainer data
    // 3. Parse their Pokemon data
    // 4. Move to trade selection

    static uint16_t bytes_exchanged = 0;

    // TODO: Implement full trainer data exchange
    // For now, just count bytes and move to next state

    bytes_exchanged++;
    if (bytes_exchanged >= 424) {
        conn->state = LINK_STATE_TRADE_SELECT;
        bytes_exchanged = 0;
    }
}

// Trade selection handler
void handle_trade_select(LinkConnection *conn, uint8_t received) {
    // User selects which Pokemon to trade
    if (received >= GB_CMD_TRADE_SELECT && received <= GB_CMD_TRADE_SELECT + 5) {
        // Pokemon selected (index 0-5)
        uint8_t selected_index = received - GB_CMD_TRADE_SELECT;

        // Move to Pokemon exchange
        conn->state = LINK_STATE_POKEMON_EXCHANGE;
    } else if (received == GB_CMD_TRADE_CANCEL) {
        // Trade cancelled
        gb_link_reset(conn);
    }
}

// Pokemon exchange handler
void handle_pokemon_exchange(LinkConnection *conn, uint8_t received) {
    // Exchange the actual Pokemon data
    // This is where we'll store the received Pokemon

    static uint16_t bytes_exchanged = 0;

    // TODO: Implement Pokemon data storage

    bytes_exchanged++;
    if (bytes_exchanged >= 64) {  // Gen 1 party Pokemon size
        conn->state = LINK_STATE_TRADE_COMPLETE;
        bytes_exchanged = 0;
    }
}
