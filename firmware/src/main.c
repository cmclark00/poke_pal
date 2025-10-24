#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/flash.h"
#include "hardware/gpio.h"
#include "pokemon_data.h"
#include "storage.h"
#include "gb_link.h"
#include "usb_protocol.h"

// LED pin for status indication
#define LED_PIN 25

// Global contexts
static LinkConnection link_conn;
static USBProtocol usb_proto;

// Initialize hardware
void hardware_init(void) {
    // Initialize standard I/O for USB
    stdio_init_all();

    // Initialize LED
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    // Blink LED to show we're alive
    for (int i = 0; i < 3; i++) {
        gpio_put(LED_PIN, 1);
        sleep_ms(100);
        gpio_put(LED_PIN, 0);
        sleep_ms(100);
    }
}

int main(void) {
    // Initialize hardware
    hardware_init();

    // Initialize storage system
    if (!storage_init()) {
        // Flash LED rapidly to indicate error
        while (true) {
            gpio_put(LED_PIN, 1);
            sleep_ms(50);
            gpio_put(LED_PIN, 0);
            sleep_ms(50);
        }
    }

    // Initialize Game Boy link cable
    gb_link_init(&link_conn);

    // Initialize USB protocol
    usb_protocol_init(&usb_proto);

    printf("PokePal initialized!\n");
    printf("Pokemon count: %u\n", storage_get_count());

    // Main loop
    while (true) {
        // Update Game Boy link cable (check for trades)
        gb_link_update(&link_conn);

        // Update USB protocol (handle PC commands)
        usb_protocol_update(&usb_proto);

        // LED indicates link cable activity
        if (link_conn.connected) {
            gpio_put(LED_PIN, 1);
        } else {
            gpio_put(LED_PIN, 0);
        }

        // Small delay to prevent busy-waiting
        sleep_ms(1);
    }

    return 0;
}
