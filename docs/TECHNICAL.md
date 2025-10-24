# PokePal Technical Documentation

This document provides technical details about PokePal's architecture, protocols, and implementation.

## Architecture Overview

PokePal consists of three main components:

1. **RP2040 Firmware** - Handles Game Boy link cable communication and Pokemon storage
2. **USB Communication Layer** - Provides serial interface between device and PC
3. **PC Web Application** - User interface for viewing and managing Pokemon

```
┌─────────────┐      Link Cable      ┌──────────────┐
│  Game Boy   │◄────────────────────►│  RP2040-Zero │
│   Console   │                       │   (PokePal)  │
└─────────────┘                       └──────┬───────┘
                                             │ USB
                                             │
                                       ┌─────▼─────┐
                                       │    PC     │
                                       │ (Python)  │
                                       └───────────┘
```

## Game Boy Link Cable Protocol

### Physical Layer

The Game Boy link cable uses a simple serial protocol:
- **CLK (Clock)**: Serial clock signal (provided by master)
- **SI (Serial In)**: Data from other device
- **SO (Serial Out)**: Data to other device
- **GND**: Ground

Timing:
- Original DMG: ~8 kbit/s (1024 Hz)
- Game Boy Color: up to 512 kbit/s (high-speed mode)

### Protocol Implementation

The link cable protocol is master-slave:
1. One device acts as master (provides clock)
2. Data exchange is simultaneous (both send/receive at once)
3. Each bit is clocked on the falling edge

```c
// Example byte exchange (simplified)
uint8_t exchange_byte(uint8_t tx_byte) {
    uint8_t rx_byte = 0;
    for (int i = 7; i >= 0; i--) {
        // Set output bit
        gpio_put(SO_PIN, (tx_byte >> i) & 1);

        // Clock low
        gpio_put(CLK_PIN, 0);
        sleep_us(60);

        // Read input bit
        if (gpio_get(SI_PIN)) {
            rx_byte |= (1 << i);
        }

        // Clock high
        gpio_put(CLK_PIN, 1);
        sleep_us(60);
    }
    return rx_byte;
}
```

### Pokemon Trade Protocol

The trade protocol consists of several phases:

#### 1. Role Negotiation
```
Master: 0x01 →
       ← 0x02 :Slave
Master: 0x00 →
       ← 0x00 :Slave
Master: 0x00 →
       ← 0x00 :Slave
```

#### 2. Synchronization
```
Master: 0x60 →
       ← 0x60 :Slave
```

#### 3. Destination Selection
```
Master: 0xD4 → (Trade Center)
       ← 0xD4 :Slave (Acknowledge)
```

Options:
- `0xD4`: Trade Center
- `0xD5`: Colosseum
- `0xD6`: Cancel

#### 4. Trade Center Entry
Both devices send `0x60` to indicate they're ready.

#### 5. Trainer Data Exchange
Exchange 424-byte trainer data structure (Gen 1):
- Party count (1 byte)
- Species list (7 bytes)
- Party Pokemon data (6 × 64 bytes)
- OT names (6 × 11 bytes)
- Nicknames (6 × 11 bytes)

#### 6. Pokemon Selection
Select Pokemon by index:
- `0x60-0x65`: Select party member 0-5
- `0x62`: Confirm trade
- `0x61`: Cancel

#### 7. Pokemon Exchange
Exchange selected Pokemon data (64 bytes for Gen 1, 48 bytes for Gen 2).

## Pokemon Data Structures

### Generation 1 (44 bytes for party, 33 for box)

```c
struct Gen1BoxPokemon {
    uint8_t  species;           // 0x00: Species index
    uint16_t current_hp;        // 0x01: Current HP (party only)
    uint8_t  level;             // 0x03: Level (party only)
    uint8_t  status;            // 0x04: Status condition
    uint8_t  type1;             // 0x05: Type 1
    uint8_t  type2;             // 0x06: Type 2
    uint8_t  catch_rate;        // 0x07: Catch rate
    uint8_t  moves[4];          // 0x08: Moves
    uint16_t trainer_id;        // 0x0C: OT ID
    uint8_t  exp[3];            // 0x0E: Experience (24-bit)
    uint16_t hp_ev;             // 0x11: HP EV
    uint16_t attack_ev;         // 0x13: Attack EV
    uint16_t defense_ev;        // 0x15: Defense EV
    uint16_t speed_ev;          // 0x17: Speed EV
    uint16_t special_ev;        // 0x19: Special EV
    uint16_t iv_data;           // 0x1B: IV data
    uint8_t  move_pp[4];        // 0x1D: PP values
};
```

### Generation 2 (48 bytes for party, 32 for box)

```c
struct Gen2BoxPokemon {
    uint8_t  species;           // 0x00: Species index
    uint8_t  held_item;         // 0x01: Held item
    uint8_t  moves[4];          // 0x02: Moves
    uint16_t trainer_id;        // 0x06: OT ID
    uint8_t  exp[3];            // 0x08: Experience (24-bit)
    uint16_t hp_ev;             // 0x0B: HP EV
    uint16_t attack_ev;         // 0x0D: Attack EV
    uint16_t defense_ev;        // 0x0F: Defense EV
    uint16_t speed_ev;          // 0x11: Speed EV
    uint16_t special_ev;        // 0x13: Special EV (unused in Gen 2)
    uint16_t iv_data;           // 0x15: IV data
    uint8_t  move_pp[4];        // 0x17: PP values
    uint8_t  friendship;        // 0x1B: Friendship
    uint8_t  pokerus;           // 0x1C: Pokerus status
    uint16_t caught_data;       // 0x1D: Caught data (Crystal)
    uint8_t  level;             // 0x1F: Level
};
```

### IV Data Format

IVs are packed into 16 bits:
```
Bits  0-3:  Attack IV  (0-15)
Bits  4-7:  Defense IV (0-15)
Bits  8-11: Speed IV   (0-15)
Bits 12-15: Special IV (0-15)
```

Gen 2 adds Special Attack and Special Defense derived from Special IV.

## Storage System

### Flash Memory Layout

```
┌────────────────────────────┐
│  Program Code (~800 KB)    │  0x000000
├────────────────────────────┤
│  Free Space                │
├────────────────────────────┤
│  Storage Area (1 MB)       │  0x100000
│  ├─ Metadata (4 KB)        │
│  ├─ Boxes (30 × 64 bytes)  │
│  └─ Pokemon Data           │
└────────────────────────────┘  0x200000 (2 MB total)
```

### Storage Metadata

```c
struct StorageMetadata {
    uint32_t magic;             // 0x504B5354 ("PKST")
    uint32_t version;           // Storage format version
    uint32_t pokemon_count;     // Number of stored Pokemon
    uint32_t next_free_slot;    // Next available slot
    uint8_t  reserved[4080];    // Padding to 4096 bytes
};
```

### Stored Pokemon Format

```c
struct StoredPokemon {
    uint32_t magic;             // 0x504F4B45 ("POKE")
    uint32_t generation;        // 1 or 2
    uint32_t timestamp;         // Unix timestamp
    uint8_t  ot_name[11];       // Original Trainer name
    uint8_t  nickname[11];      // Pokemon nickname
    union {
        Gen1BoxPokemon gen1;
        Gen2BoxPokemon gen2;
    } data;
    uint16_t checksum;          // Data integrity check
};
```

### Flash Operations

Flash can only be erased in 4KB sectors:
```c
// Erase a sector
flash_range_erase(offset, FLASH_SECTOR_SIZE);

// Write data (must be 256-byte aligned)
flash_range_program(offset, data, length);

// Read data (direct memory mapping)
memcpy(dest, (uint8_t*)(XIP_BASE + offset), length);
```

## USB Communication Protocol

### Text-Based Protocol

Commands and responses are newline-terminated ASCII:

**Request Format:**
```
COMMAND [args]\n
```

**Response Format:**
```
OK [data]\n
ERROR [message]\n
```

### Commands

| Command | Arguments | Response | Description |
|---------|-----------|----------|-------------|
| `PING` | None | `PONG` | Test connection |
| `INFO` | None | JSON object | Device information |
| `LIST` | None | JSON object | List all Pokemon slots |
| `GET` | `<slot>` | JSON object | Get Pokemon data |
| `DELETE` | `<slot>` | Status | Delete Pokemon |
| `FORMAT` | None | Status | Format storage |
| `BOXES` | None | JSON object | Get box data |

### Example Session

```
→ PING\n
← OK PONG\n

→ INFO\n
← OK {"version":1,"count":5,"max":15000,"device":"PokePal"}\n

→ LIST\n
← OK {"count":5,"slots":[0,1,2,3,4]}\n

→ GET 0\n
← OK {"gen":1,"species":25,"level":50,"ot":"ASH",...}\n

→ DELETE 0\n
← OK Deleted\n
```

## PC Application Architecture

### Backend (Flask)

REST API endpoints:
- `POST /api/connect` - Connect to device
- `POST /api/disconnect` - Disconnect
- `GET /api/status` - Connection status
- `GET /api/pokemon` - List all Pokemon
- `GET /api/pokemon/<slot>` - Get specific Pokemon
- `DELETE /api/pokemon/<slot>` - Delete Pokemon
- `GET /api/boxes` - Get box information

### Frontend (JavaScript)

Single-page application:
- Automatically connects to device
- Real-time Pokemon display
- Search and filter capabilities
- Modal details view
- Responsive grid layout

## Performance Considerations

### Link Cable Timing

The RP2040's PIO (Programmable I/O) should be used for accurate timing:
```c
// PIO state machine for link cable
.wrap_target
    wait 0 pin 0        ; Wait for clock low
    in pins, 1          ; Read data bit
    wait 1 pin 0        ; Wait for clock high
.wrap
```

### Flash Wear Leveling

Flash has limited write cycles (~100,000):
- Metadata is written frequently (on each Pokemon store)
- Consider implementing wear leveling
- Current implementation: simple linear allocation

### Storage Efficiency

Current format uses ~64 bytes per Pokemon:
- StoredPokemon struct: ~60 bytes
- Overhead: ~4 bytes
- 1 MB storage ≈ 16,000 Pokemon capacity

## Security Considerations

### Data Integrity

- Checksums validate stored Pokemon
- Magic numbers prevent reading garbage data
- Generation tagging prevents format confusion

### USB Security

- Simple text protocol (no encryption)
- Local-only communication (localhost)
- No authentication required

**Note**: PokePal is designed for personal use. Do not expose the web interface to the internet without proper security measures.

## Future Enhancements

### Bidirectional Trading

To support trading Pokemon back to games:
1. Store party Pokemon format (not just box format)
2. Implement "send Pokemon" state in trade protocol
3. Add UI for selecting Pokemon to trade
4. Maintain trainer data for valid trades

### Advanced Storage

- Implement wear leveling for flash
- Add compression for Pokemon data
- Support for Pokemon Box data format
- Export/import to .pkm files

### Extended Protocol Support

- Support for Gen 3 link cable (different protocol)
- Wireless adapter support
- Multiple device synchronization

## References

- [Bulbapedia - Pokemon Data Structures](https://bulbapedia.bulbagarden.net/wiki/Pok%C3%A9mon_data_structure)
- [GBPlay Blog - Pokemon Trade Protocol](https://blog.gbplay.io/2021/05/11/Emulating-a-Pokemon-Trade-with-Generated-Link-Cable-Data.html)
- [RP2040 Datasheet](https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf)
- [Game Boy CPU Manual](http://marc.rawer.de/Gameboy/Docs/GBCPUman.pdf)
