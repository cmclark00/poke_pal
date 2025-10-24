# Building PokePal

This guide covers building both the firmware and PC application.

## Prerequisites

### Firmware Development
- [Pico SDK](https://github.com/raspberrypi/pico-sdk) installed and configured
- CMake (version 3.13 or higher)
- GCC ARM toolchain
- Game Boy Zero Link Board with RP2040-Zero

### PC Application
- Python 3.8 or higher
- pip package manager

## Building the Firmware

### 1. Set up Pico SDK

First, ensure you have the Pico SDK installed:

```bash
# Clone the Pico SDK (if not already installed)
git clone https://github.com/raspberrypi/pico-sdk.git
cd pico-sdk
git submodule update --init

# Set the PICO_SDK_PATH environment variable
export PICO_SDK_PATH=/path/to/pico-sdk
```

Add this to your `.bashrc` or `.zshrc` to make it permanent:

```bash
echo 'export PICO_SDK_PATH=/path/to/pico-sdk' >> ~/.bashrc
```

### 2. Build the Firmware

```bash
cd firmware
mkdir build
cd build

# Configure with CMake
cmake ..

# Build
make -j4
```

This will generate `pokepal.uf2` in the build directory.

### 3. Flash the Firmware

1. Hold the BOOTSEL button on your RP2040-Zero
2. Connect it to your computer via USB
3. Release the BOOTSEL button - it should appear as a USB drive
4. Copy `pokepal.uf2` to the drive
5. The device will reboot automatically with the new firmware

## Installing the PC Application

### 1. Install Python Dependencies

```bash
cd pc-app
pip install -r requirements.txt
```

### 2. Run the Server

```bash
cd backend
python server.py
```

The server will start on `http://localhost:5000`

Open this URL in your web browser to access the PokePal interface.

## Hardware Setup

### Pin Connections

The firmware expects the following GPIO connections:

- **GPIO 2**: Game Boy Link Cable Clock (CLK)
- **GPIO 3**: Game Boy Link Cable Data In (SI)
- **GPIO 4**: Game Boy Link Cable Data Out (SO)
- **GPIO 25**: Status LED (built-in LED on RP2040-Zero)

### Link Cable Connection

Your Game Boy Zero Link Board should already have the proper connections. Ensure:

1. The link cable is properly seated in the connector
2. The board is powered via USB
3. The Game Boy is powered on before initiating trades

## Troubleshooting

### Firmware Issues

**Device not recognized**
- Try a different USB cable
- Ensure the RP2040-Zero is properly seated on the board
- Check that the firmware was flashed correctly

**Link cable not working**
- Verify pin connections
- Check the link cable for damage
- Test with a known working Game Boy and game

### PC Application Issues

**Cannot connect to device**
- Ensure the firmware is running (LED should blink on startup)
- Check that the device appears as a serial port
- On Linux, you may need to add yourself to the `dialout` group:
  ```bash
  sudo usermod -a -G dialout $USER
  ```
  Log out and back in for this to take effect

**Web interface not loading**
- Ensure Flask is running (you should see output in the terminal)
- Try accessing `http://127.0.0.1:5000` instead
- Check that port 5000 is not blocked by a firewall

## Development Tips

### Debugging Firmware

Add debug output via USB serial:
```c
printf("Debug message: %d\n", some_value);
```

View debug output:
```bash
# On Linux/macOS
screen /dev/ttyACM0 115200

# On Windows, use PuTTY or a similar terminal program
```

### Testing Link Cable Communication

You can test the link cable protocol using the BGB emulator in link mode, or use another RP2040-Zero programmed as a test device.

### Modifying Pin Assignments

Edit `firmware/src/hardware.c` to change GPIO pin assignments:

```c
#define GB_LINK_CLK_PIN 2
#define GB_LINK_DATA_IN 3
#define GB_LINK_DATA_OUT 4
```

After changing pins, rebuild the firmware.
