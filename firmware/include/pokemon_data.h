#ifndef POKEMON_DATA_H
#define POKEMON_DATA_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

// Pokemon Generation 1 Data Structures
// Based on: https://bulbapedia.bulbagarden.net/wiki/Pokémon_data_structure_(Generation_I)

#define GEN1_PARTY_POKEMON_SIZE 44
#define GEN1_BOX_POKEMON_SIZE 33
#define GEN1_NAME_SIZE 11  // 10 chars + terminator
#define GEN1_MOVE_COUNT 4
#define GEN1_TRAINER_DATA_SIZE 424

// Gen 1 Pokemon data structure (44 bytes for party, 33 for box)
typedef struct __attribute__((packed)) {
    uint8_t species;           // Pokemon species index
    uint16_t current_hp;       // Current HP (party only, not in box)
    uint8_t level;             // Pokemon level (party only)
    uint8_t status;            // Status condition
    uint8_t type1;             // Type 1
    uint8_t type2;             // Type 2
    uint8_t catch_rate;        // Catch rate / held item
    uint8_t moves[GEN1_MOVE_COUNT];  // Move indices
    uint16_t trainer_id;       // Original Trainer ID
    uint32_t exp;              // Experience points (3 bytes, stored as uint32)
    uint16_t hp_ev;            // HP EV
    uint16_t attack_ev;        // Attack EV
    uint16_t defense_ev;       // Defense EV
    uint16_t speed_ev;         // Speed EV
    uint16_t special_ev;       // Special EV
    uint16_t iv_data;          // IVs stored in a special format
    uint8_t move_pp[GEN1_MOVE_COUNT];  // PP for each move
} Gen1BoxPokemon;

// Party pokemon includes the box data plus calculated stats
typedef struct __attribute__((packed)) {
    Gen1BoxPokemon box_data;
    uint8_t level;             // Level
    uint16_t max_hp;           // Maximum HP
    uint16_t attack;           // Attack stat
    uint16_t defense;          // Defense stat
    uint16_t speed;            // Speed stat
    uint16_t special;          // Special stat
} Gen1PartyPokemon;

// Pokemon Generation 2 Data Structures
// Based on: https://bulbapedia.bulbagarden.net/wiki/Pokémon_data_structure_(Generation_II)

#define GEN2_PARTY_POKEMON_SIZE 48
#define GEN2_BOX_POKEMON_SIZE 32
#define GEN2_NAME_SIZE 11
#define GEN2_MOVE_COUNT 4

// Gen 2 Pokemon data structure (32 bytes for box, 48 for party)
typedef struct __attribute__((packed)) {
    uint8_t species;           // Pokemon species index
    uint8_t held_item;         // Held item
    uint8_t moves[GEN2_MOVE_COUNT];  // Move indices
    uint16_t trainer_id;       // Original Trainer ID
    uint32_t exp;              // Experience points (3 bytes)
    uint16_t hp_ev;            // HP EV
    uint16_t attack_ev;        // Attack EV
    uint16_t defense_ev;       // Defense EV
    uint16_t speed_ev;         // Speed EV
    uint16_t special_ev;       // Special EV
    uint16_t iv_data;          // IVs stored in a special format
    uint8_t move_pp[GEN2_MOVE_COUNT];  // PP for each move
    uint8_t friendship;        // Friendship value
    uint8_t pokerus;          // Pokerus status
    uint16_t caught_data;      // Caught time/location data (Crystal only)
    uint8_t level;             // Current level (at time of deposit to box)
} Gen2BoxPokemon;

// Party pokemon includes calculated stats
typedef struct __attribute__((packed)) {
    Gen2BoxPokemon box_data;
    uint8_t status;            // Status condition
    uint8_t unused;            // Unused byte
    uint16_t current_hp;       // Current HP
    uint16_t max_hp;           // Maximum HP
    uint16_t attack;           // Attack stat
    uint16_t defense;          // Defense stat
    uint16_t speed;            // Speed stat
    uint16_t special_attack;   // Special Attack stat
    uint16_t special_defense;  // Special Defense stat
} Gen2PartyPokemon;

// Trainer data structure exchanged during trades (Gen 1)
typedef struct __attribute__((packed)) {
    uint8_t party_count;       // Number of Pokemon in party (1-6)
    uint8_t species_list[7];   // Species list (terminated by 0xFF)
    Gen1PartyPokemon party[6]; // Party Pokemon data
    uint8_t ot_names[6][GEN1_NAME_SIZE];  // Original Trainer names
    uint8_t nicknames[6][GEN1_NAME_SIZE]; // Pokemon nicknames
} Gen1TrainerData;

// Storage format for saved Pokemon
typedef enum {
    GEN_1 = 1,
    GEN_2 = 2
} PokemonGeneration;

typedef struct __attribute__((packed)) {
    uint32_t magic;            // Magic number for validation (0x504F4B45 = "POKE")
    PokemonGeneration generation;  // Which generation
    uint32_t timestamp;        // Unix timestamp when stored
    uint8_t ot_name[GEN2_NAME_SIZE];  // Original Trainer name
    uint8_t nickname[GEN2_NAME_SIZE]; // Pokemon nickname
    union {
        Gen1BoxPokemon gen1;
        Gen2BoxPokemon gen2;
    } data;
    uint16_t checksum;         // Data checksum
} StoredPokemon;

// Function prototypes
uint16_t calculate_checksum(const uint8_t *data, size_t length);
bool validate_pokemon(const StoredPokemon *pokemon);
void gen1_to_stored(const Gen1PartyPokemon *party, const uint8_t *ot_name,
                    const uint8_t *nickname, StoredPokemon *stored);
void gen2_to_stored(const Gen2PartyPokemon *party, const uint8_t *ot_name,
                    const uint8_t *nickname, StoredPokemon *stored);

#endif // POKEMON_DATA_H
