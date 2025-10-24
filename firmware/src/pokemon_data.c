#include "pokemon_data.h"
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 0x504F4B45  // "POKE" in ASCII

// Calculate a simple checksum for data validation
uint16_t calculate_checksum(const uint8_t *data, size_t length) {
    uint16_t checksum = 0;
    for (size_t i = 0; i < length; i++) {
        checksum += data[i];
    }
    return checksum;
}

// Validate a stored Pokemon entry
bool validate_pokemon(const StoredPokemon *pokemon) {
    // Check magic number
    if (pokemon->magic != MAGIC_NUMBER) {
        return false;
    }

    // Check generation is valid
    if (pokemon->generation != GEN_1 && pokemon->generation != GEN_2) {
        return false;
    }

    // Calculate and verify checksum
    size_t data_size = sizeof(StoredPokemon) - sizeof(uint16_t);
    uint16_t calculated = calculate_checksum((const uint8_t*)pokemon, data_size);

    return calculated == pokemon->checksum;
}

// Convert Gen 1 party Pokemon to storage format
void gen1_to_stored(const Gen1PartyPokemon *party, const uint8_t *ot_name,
                    const uint8_t *nickname, StoredPokemon *stored) {
    memset(stored, 0, sizeof(StoredPokemon));

    stored->magic = MAGIC_NUMBER;
    stored->generation = GEN_1;
    stored->timestamp = (uint32_t)time(NULL);

    // Copy names (ensure null termination)
    memcpy(stored->ot_name, ot_name, GEN1_NAME_SIZE);
    memcpy(stored->nickname, nickname, GEN1_NAME_SIZE);
    stored->ot_name[GEN1_NAME_SIZE - 1] = '\0';
    stored->nickname[GEN1_NAME_SIZE - 1] = '\0';

    // Copy box data (the first 33 bytes of party data)
    memcpy(&stored->data.gen1, &party->box_data, sizeof(Gen1BoxPokemon));

    // Calculate checksum
    size_t data_size = sizeof(StoredPokemon) - sizeof(uint16_t);
    stored->checksum = calculate_checksum((const uint8_t*)stored, data_size);
}

// Convert Gen 2 party Pokemon to storage format
void gen2_to_stored(const Gen2PartyPokemon *party, const uint8_t *ot_name,
                    const uint8_t *nickname, StoredPokemon *stored) {
    memset(stored, 0, sizeof(StoredPokemon));

    stored->magic = MAGIC_NUMBER;
    stored->generation = GEN_2;
    stored->timestamp = (uint32_t)time(NULL);

    // Copy names (ensure null termination)
    memcpy(stored->ot_name, ot_name, GEN2_NAME_SIZE);
    memcpy(stored->nickname, nickname, GEN2_NAME_SIZE);
    stored->ot_name[GEN2_NAME_SIZE - 1] = '\0';
    stored->nickname[GEN2_NAME_SIZE - 1] = '\0';

    // Copy box data
    memcpy(&stored->data.gen2, &party->box_data, sizeof(Gen2BoxPokemon));

    // Calculate checksum
    size_t data_size = sizeof(StoredPokemon) - sizeof(uint16_t);
    stored->checksum = calculate_checksum((const uint8_t*)stored, data_size);
}
