cmake_minimum_required(VERSION 3.13)

# Check if PICO_SDK_PATH is set
if (DEFINED ENV{PICO_SDK_PATH})
    set(PICO_SDK_PATH $ENV{PICO_SDK_PATH})
    message("Using PICO_SDK_PATH from environment: ${PICO_SDK_PATH}")
endif()

# Try to find pico_sdk_import.cmake
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/pico_sdk_import.cmake")
    # Local copy
    include(${CMAKE_CURRENT_LIST_DIR}/pico_sdk_import.cmake)
elseif (DEFINED PICO_SDK_PATH)
    # From PICO_SDK_PATH
    include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)
else()
    message(FATAL_ERROR "\n"
        "======================================\n"
        "PICO SDK NOT FOUND!\n"
        "======================================\n"
        "Please do ONE of the following:\n\n"
        "1. Set PICO_SDK_PATH environment variable:\n"
        "   export PICO_SDK_PATH=/path/to/pico-sdk\n\n"
        "2. Or install Pico SDK:\n"
        "   git clone https://github.com/raspberrypi/pico-sdk.git\n"
        "   cd pico-sdk\n"
        "   git submodule update --init\n"
        "   export PICO_SDK_PATH=$(pwd)\n\n"
        "3. Or copy pico_sdk_import.cmake to the firmware directory\n"
        "======================================\n")
endif()

project(pokepal C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

# Initialize the Pico SDK
pico_sdk_init()

# Add our executable
add_executable(pokepal
    src/main.c
    src/pokemon_data.c
    src/storage.c
    src/gb_link.c
    src/usb_protocol.c
    src/hardware.c
)

# Include directories
target_include_directories(pokepal PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
)

# Link libraries
target_link_libraries(pokepal
    pico_stdlib
    hardware_flash
    hardware_gpio
    hardware_spi
    hardware_pio
)

# Enable USB output, disable UART output
pico_enable_stdio_usb(pokepal 1)
pico_enable_stdio_uart(pokepal 0)

# Create map/bin/hex/uf2 files
pico_add_extra_outputs(pokepal)
