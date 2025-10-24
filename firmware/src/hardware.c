#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "hardware/flash.h"
#include "hardware/sync.h"
#include "hardware/pio.h"
#include "hardware/gpio.h"

// Game Boy Link Cable Hardware Interface
// Pins for RP2040-Zero connected to Game Boy Link Port
#define GB_LINK_CLK_PIN 2   // Serial Clock (master provides clock)
#define GB_LINK_DATA_IN 3   // Serial Data In (from Game Boy)
#define GB_LINK_DATA_OUT 4  // Serial Data Out (to Game Boy)

// Flash memory functions using Pico SDK

void flash_hw_init(void) {
    // Flash is always available on RP2040, no init needed
}

bool flash_hw_erase_sector(uint32_t offset) {
    // Disable interrupts during flash operations
    uint32_t ints = save_and_disable_interrupts();

    // Erase sector (4K)
    flash_range_erase(offset, FLASH_SECTOR_SIZE);

    restore_interrupts(ints);
    return true;
}

bool flash_hw_write(uint32_t offset, const uint8_t *data, size_t length) {
    // Flash writes must be 256-byte aligned
    // Pad data if necessary
    uint8_t buffer[256];
    size_t bytes_written = 0;

    while (bytes_written < length) {
        size_t chunk_size = (length - bytes_written) < 256 ? (length - bytes_written) : 256;

        // Prepare buffer
        memset(buffer, 0xFF, sizeof(buffer));
        memcpy(buffer, data + bytes_written, chunk_size);

        // Disable interrupts during flash operations
        uint32_t ints = save_and_disable_interrupts();

        // Write page
        flash_range_program(offset + bytes_written, buffer, 256);

        restore_interrupts(ints);

        bytes_written += chunk_size;
    }

    return true;
}

bool flash_hw_read(uint32_t offset, uint8_t *data, size_t length) {
    // Flash is memory-mapped at XIP_BASE
    const uint8_t *flash_data = (const uint8_t *)(XIP_BASE + offset);
    memcpy(data, flash_data, length);
    return true;
}

// Game Boy Link Cable Hardware Functions

void gb_link_hw_init(void) {
    // Initialize GPIO pins for link cable
    gpio_init(GB_LINK_CLK_PIN);
    gpio_init(GB_LINK_DATA_IN);
    gpio_init(GB_LINK_DATA_OUT);

    // Set directions
    gpio_set_dir(GB_LINK_CLK_PIN, GPIO_OUT);  // We'll act as master
    gpio_set_dir(GB_LINK_DATA_IN, GPIO_IN);
    gpio_set_dir(GB_LINK_DATA_OUT, GPIO_OUT);

    // Set initial states
    gpio_put(GB_LINK_CLK_PIN, 1);  // CLK idle high
    gpio_put(GB_LINK_DATA_OUT, 1); // Data idle high
}

uint8_t gb_link_hw_exchange(uint8_t byte) {
    // Software bit-banging implementation
    // For production, this should use PIO for accurate timing
    // Game Boy link cable runs at ~8 kbit/s (original) or 512 kbit/s (GBC high-speed)

    uint8_t received = 0;

    for (int bit = 7; bit >= 0; bit--) {
        // Set data line
        gpio_put(GB_LINK_DATA_OUT, (byte >> bit) & 1);

        // Wait a bit
        sleep_us(15);  // ~8kHz clock

        // Clock low
        gpio_put(GB_LINK_CLK_PIN, 0);
        sleep_us(60);

        // Read data in
        if (gpio_get(GB_LINK_DATA_IN)) {
            received |= (1 << bit);
        }

        // Clock high
        gpio_put(GB_LINK_CLK_PIN, 1);
        sleep_us(60);
    }

    return received;
}

bool gb_link_hw_is_connected(void) {
    // Simple connection detection:
    // If data line is floating high, likely connected
    // This is a simplified check - real implementation should be more robust
    return gpio_get(GB_LINK_DATA_IN);
}

// USB Hardware Functions

void usb_hw_init(void) {
    // stdio_init_all() already initialized USB in main
}

int usb_hw_read(uint8_t *buffer, int length) {
    int count = 0;
    while (count < length) {
        int c = getchar_timeout_us(0);  // Non-blocking read
        if (c == PICO_ERROR_TIMEOUT) {
            break;
        }
        buffer[count++] = (uint8_t)c;
    }
    return count;
}

int usb_hw_write(const uint8_t *buffer, int length) {
    for (int i = 0; i < length; i++) {
        putchar(buffer[i]);
    }
    fflush(stdout);
    return length;
}
