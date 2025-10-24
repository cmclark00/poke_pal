#include "storage.h"
#include "hardware/flash.h"
#include <string.h>
#include <stdio.h>

// Hardware-specific flash functions (to be implemented for RP2040)
// These will use the Pico SDK flash functions
extern void flash_hw_init(void);
extern bool flash_hw_erase_sector(uint32_t offset);
extern bool flash_hw_write(uint32_t offset, const uint8_t *data, size_t length);
extern bool flash_hw_read(uint32_t offset, uint8_t *data, size_t length);

#define STORAGE_MAGIC 0x504B5354  // "PKST" in ASCII
#define STORAGE_VERSION 1

// Calculate flash addresses
uint32_t get_metadata_flash_address(void) {
    return FLASH_TARGET_OFFSET;
}

uint32_t get_box_flash_address(uint32_t box_index) {
    // Boxes stored after metadata
    return FLASH_TARGET_OFFSET + FLASH_SECTOR_SIZE +
           (box_index * sizeof(StorageBox));
}

uint32_t get_pokemon_flash_address(uint32_t slot) {
    // Pokemon data stored after metadata and boxes
    uint32_t base = FLASH_TARGET_OFFSET + FLASH_SECTOR_SIZE +
                    (MAX_BOXES * sizeof(StorageBox));
    return base + (slot * sizeof(StoredPokemon));
}

// Initialize the storage system
bool storage_init(void) {
    flash_hw_init();

    StorageMetadata meta;
    if (!storage_get_metadata(&meta)) {
        // No valid metadata found, format storage
        return storage_format();
    }

    return true;
}

// Format the storage area
bool storage_format(void) {
    // Erase metadata sector
    if (!flash_hw_erase_sector(get_metadata_flash_address())) {
        return false;
    }

    // Initialize metadata
    StorageMetadata meta;
    memset(&meta, 0, sizeof(StorageMetadata));
    meta.magic = STORAGE_MAGIC;
    meta.version = STORAGE_VERSION;
    meta.pokemon_count = 0;
    meta.next_free_slot = 0;

    // Write metadata
    if (!flash_hw_write(get_metadata_flash_address(),
                        (const uint8_t*)&meta, sizeof(StorageMetadata))) {
        return false;
    }

    // Initialize boxes
    for (uint32_t i = 0; i < MAX_BOXES; i++) {
        StorageBox box;
        memset(&box, 0, sizeof(StorageBox));
        snprintf((char*)box.box_name, sizeof(box.box_name), "Box %d", i + 1);

        if (!storage_set_box(i, &box)) {
            return false;
        }
    }

    return true;
}

// Get storage metadata
bool storage_get_metadata(StorageMetadata *meta) {
    if (!flash_hw_read(get_metadata_flash_address(),
                       (uint8_t*)meta, sizeof(StorageMetadata))) {
        return false;
    }

    // Validate magic number
    if (meta->magic != STORAGE_MAGIC) {
        return false;
    }

    return true;
}

// Store a new Pokemon
int32_t storage_save_pokemon(const StoredPokemon *pokemon) {
    // Validate Pokemon data
    if (!validate_pokemon(pokemon)) {
        return -1;
    }

    // Get current metadata
    StorageMetadata meta;
    if (!storage_get_metadata(&meta)) {
        return -1;
    }

    // Check if we have space
    if (meta.next_free_slot >= MAX_STORED_POKEMON) {
        return -1;
    }

    // Calculate flash address for this Pokemon
    uint32_t slot = meta.next_free_slot;
    uint32_t address = get_pokemon_flash_address(slot);

    // Write Pokemon data
    if (!flash_hw_write(address, (const uint8_t*)pokemon, sizeof(StoredPokemon))) {
        return -1;
    }

    // Update metadata
    meta.pokemon_count++;
    meta.next_free_slot++;

    // Write updated metadata
    // Note: Need to erase sector first, then rewrite
    if (!flash_hw_erase_sector(get_metadata_flash_address())) {
        return -1;
    }

    if (!flash_hw_write(get_metadata_flash_address(),
                        (const uint8_t*)&meta, sizeof(StorageMetadata))) {
        return -1;
    }

    return (int32_t)slot;
}

// Load a Pokemon from storage
bool storage_load_pokemon(uint32_t slot, StoredPokemon *pokemon) {
    if (slot >= MAX_STORED_POKEMON) {
        return false;
    }

    uint32_t address = get_pokemon_flash_address(slot);

    if (!flash_hw_read(address, (uint8_t*)pokemon, sizeof(StoredPokemon))) {
        return false;
    }

    // Validate loaded Pokemon
    return validate_pokemon(pokemon);
}

// Delete a Pokemon (mark as deleted by zeroing magic number)
bool storage_delete_pokemon(uint32_t slot) {
    StoredPokemon pokemon;
    if (!storage_load_pokemon(slot, &pokemon)) {
        return false;
    }

    // Zero out the magic number
    pokemon.magic = 0;

    uint32_t address = get_pokemon_flash_address(slot);

    // Note: Flash can only be erased in sectors, so we can't truly delete
    // individual Pokemon without rewriting the entire sector.
    // For now, we'll mark it as deleted by zeroing the magic number.
    // A proper implementation would need garbage collection.

    return flash_hw_write(address, (const uint8_t*)&pokemon, sizeof(StoredPokemon));
}

// Get Pokemon count
uint32_t storage_get_count(void) {
    StorageMetadata meta;
    if (!storage_get_metadata(&meta)) {
        return 0;
    }
    return meta.pokemon_count;
}

// List all stored Pokemon
uint32_t storage_list_pokemon(uint32_t *slots, uint32_t max_count) {
    StorageMetadata meta;
    if (!storage_get_metadata(&meta)) {
        return 0;
    }

    uint32_t count = 0;
    for (uint32_t i = 0; i < meta.next_free_slot && count < max_count; i++) {
        StoredPokemon pokemon;
        if (storage_load_pokemon(i, &pokemon)) {
            slots[count++] = i;
        }
    }

    return count;
}

// Get a box
bool storage_get_box(uint32_t box_index, StorageBox *box) {
    if (box_index >= MAX_BOXES) {
        return false;
    }

    uint32_t address = get_box_flash_address(box_index);
    return flash_hw_read(address, (uint8_t*)box, sizeof(StorageBox));
}

// Set a box
bool storage_set_box(uint32_t box_index, const StorageBox *box) {
    if (box_index >= MAX_BOXES) {
        return false;
    }

    uint32_t address = get_box_flash_address(box_index);
    return flash_hw_write(address, (const uint8_t*)box, sizeof(StorageBox));
}

// Add Pokemon to box
bool storage_add_to_box(uint32_t box_index, uint32_t slot_index) {
    StorageBox box;
    if (!storage_get_box(box_index, &box)) {
        return false;
    }

    // Find empty slot in box
    for (uint32_t i = 0; i < POKEMON_PER_BOX; i++) {
        if (box.pokemon_indices[i] == 0) {
            box.pokemon_indices[i] = slot_index + 1;  // Store as 1-based index
            return storage_set_box(box_index, &box);
        }
    }

    return false;  // Box is full
}

// Remove Pokemon from box
bool storage_remove_from_box(uint32_t box_index, uint32_t pokemon_index) {
    StorageBox box;
    if (!storage_get_box(box_index, &box)) {
        return false;
    }

    if (pokemon_index >= POKEMON_PER_BOX) {
        return false;
    }

    box.pokemon_indices[pokemon_index] = 0;  // Mark as empty
    return storage_set_box(box_index, &box);
}
