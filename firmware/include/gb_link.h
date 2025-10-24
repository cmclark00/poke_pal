#ifndef GB_LINK_H
#define GB_LINK_H

#include <stdint.h>
#include <stdbool.h>

// Game Boy Link Cable Protocol Constants
// Based on: https://blog.gbplay.io/2021/05/11/Emulating-a-Pokemon-Trade-with-Generated-Link-Cable-Data.html

// Protocol sync bytes
#define GB_SYNC_BYTE 0x60
#define GB_IDLE_BYTE 0x00
#define GB_PREAMBLE_BYTE 0xFE

// Role negotiation
#define GB_ROLE_MASTER 0x01
#define GB_ROLE_SLAVE 0x02

// Link destination selection (master sends these)
#define GB_DEST_TRADE_CENTER 0xD4
#define GB_DEST_COLOSSEUM 0xD5
#define GB_DEST_CANCEL 0xD6

// Trade commands
#define GB_CMD_TRADE_SELECT 0x60  // Base value, add party index (0-5)
#define GB_CMD_TRADE_CONFIRM 0x62
#define GB_CMD_TRADE_CANCEL 0x61

// Link cable state machine
typedef enum {
    LINK_STATE_IDLE,
    LINK_STATE_ROLE_NEGOTIATE,
    LINK_STATE_SYNC,
    LINK_STATE_DEST_SELECT,
    LINK_STATE_TRADE_CENTER_ENTRY,
    LINK_STATE_TRAINER_EXCHANGE,
    LINK_STATE_TRADE_SELECT,
    LINK_STATE_TRADE_CONFIRM,
    LINK_STATE_POKEMON_EXCHANGE,
    LINK_STATE_TRADE_COMPLETE,
    LINK_STATE_ERROR
} LinkState;

typedef enum {
    LINK_ROLE_NONE,
    LINK_ROLE_MASTER,
    LINK_ROLE_SLAVE
} LinkRole;

// Link cable connection context
typedef struct {
    LinkState state;
    LinkRole role;
    uint8_t tx_buffer[512];
    uint8_t rx_buffer[512];
    uint16_t tx_index;
    uint16_t rx_index;
    uint16_t tx_length;
    uint16_t rx_length;
    bool connected;
} LinkConnection;

// Function prototypes

// Initialize the link cable connection
void gb_link_init(LinkConnection *conn);

// Reset the link cable connection
void gb_link_reset(LinkConnection *conn);

// Main link cable protocol handler (call repeatedly in main loop)
void gb_link_update(LinkConnection *conn);

// Send a byte over the link cable
bool gb_link_send_byte(uint8_t byte);

// Receive a byte from the link cable
bool gb_link_receive_byte(uint8_t *byte);

// Exchange a byte (simultaneous send/receive)
uint8_t gb_link_exchange_byte(uint8_t byte);

// State machine handlers
void handle_role_negotiation(LinkConnection *conn, uint8_t received);
void handle_sync(LinkConnection *conn, uint8_t received);
void handle_dest_selection(LinkConnection *conn, uint8_t received);
void handle_trade_center_entry(LinkConnection *conn, uint8_t received);
void handle_trainer_exchange(LinkConnection *conn, uint8_t received);
void handle_trade_select(LinkConnection *conn, uint8_t received);
void handle_pokemon_exchange(LinkConnection *conn, uint8_t received);

#endif // GB_LINK_H
