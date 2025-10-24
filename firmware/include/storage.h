#ifndef STORAGE_H
#define STORAGE_H

#include <stdint.h>
#include <stdbool.h>
#include "pokemon_data.h"

// Flash storage configuration
// RP2040-Zero has 2MB flash, use the last 1MB for Pokemon storage
#define FLASH_TARGET_OFFSET (1024 * 1024)  // Start at 1MB offset
// FLASH_SECTOR_SIZE is defined in hardware/flash.h (4096 bytes)
#define MAX_STORED_POKEMON 15000            // Maximum Pokemon we can store

// Storage metadata (stored at the beginning of the storage area)
typedef struct __attribute__((packed)) {
    uint32_t magic;              // Magic number for validation (0x504B5354 = "PKST")
    uint32_t version;            // Storage format version
    uint32_t pokemon_count;      // Number of stored Pokemon
    uint32_t next_free_slot;     // Next available storage slot
    uint8_t reserved[4080];      // Pad to sector size (4096 bytes)
} StorageMetadata;

// Box system (similar to in-game PC boxes)
#define POKEMON_PER_BOX 20
#define MAX_BOXES 30

typedef struct __attribute__((packed)) {
    uint8_t box_name[16];        // Box name
    uint32_t pokemon_indices[POKEMON_PER_BOX];  // Indices to stored Pokemon (0 = empty)
} StorageBox;

// Function prototypes

// Initialize the storage system
bool storage_init(void);

// Format the storage area (erase all data)
bool storage_format(void);

// Get storage metadata
bool storage_get_metadata(StorageMetadata *meta);

// Store a new Pokemon, returns the slot index or -1 on error
int32_t storage_save_pokemon(const StoredPokemon *pokemon);

// Load a Pokemon from a specific slot
bool storage_load_pokemon(uint32_t slot, StoredPokemon *pokemon);

// Delete a Pokemon from a specific slot
bool storage_delete_pokemon(uint32_t slot);

// Get the number of stored Pokemon
uint32_t storage_get_count(void);

// List all stored Pokemon (returns array of slot indices)
uint32_t storage_list_pokemon(uint32_t *slots, uint32_t max_count);

// Box management
bool storage_get_box(uint32_t box_index, StorageBox *box);
bool storage_set_box(uint32_t box_index, const StorageBox *box);
bool storage_add_to_box(uint32_t box_index, uint32_t slot_index);
bool storage_remove_from_box(uint32_t box_index, uint32_t pokemon_index);

// Internal helper functions
uint32_t get_pokemon_flash_address(uint32_t slot);
uint32_t get_metadata_flash_address(void);
uint32_t get_box_flash_address(uint32_t box_index);

#endif // STORAGE_H
