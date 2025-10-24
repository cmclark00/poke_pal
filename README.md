# PokePal - Personal Pokemon Storage Device

A portable Pokemon storage solution using the Game Boy Zero Link Board, allowing you to trade Pokemon from Gen 1 & 2 games to a physical device and manage them via a web interface.

## Features

- Trade Pokemon from Gen 1 (Red/Blue/Yellow) and Gen 2 (Gold/Silver/Crystal) games to the device
- Trade Pokemon back to any compatible game
- Store thousands of Pokemon on the device's onboard flash memory
- View and manage your Pokemon collection via a localhost web app
- See detailed stats, moves, and information for each stored Pokemon
- Organize Pokemon in boxes like the in-game PC system

## Hardware Requirements

- [Game Boy Zero Link Board](https://github.com/weimanc/game-boy-zero-link-board) with RP2040-Zero
- Game Boy Color / FPGBC / ModRetro Chromatic
- USB cable for connecting to PC
- Link cable for connecting to Game Boy

## Project Structure

```
poke_pal/
├── firmware/          # RP2040 firmware (C/C++)
│   ├── src/          # Source files
│   └── include/      # Header files
├── pc-app/           # PC web application
│   ├── backend/      # Python backend (Flask/FastAPI)
│   └── frontend/     # Web frontend (HTML/CSS/JS)
└── docs/             # Documentation
```

## Getting Started

### Quick Setup

1. **Build and flash the firmware** (see [docs/BUILDING.md](docs/BUILDING.md))
   ```bash
   cd firmware
   mkdir build && cd build
   cmake ..
   make
   # Copy pokepal.uf2 to RP2040-Zero in bootloader mode
   ```

2. **Install PC application dependencies**
   ```bash
   cd pc-app
   pip install -r requirements.txt
   ```

3. **Run the web server**
   ```bash
   cd pc-app/backend
   python server.py
   ```

4. **Open the web interface**
   - Navigate to `http://localhost:5000` in your browser
   - Click "Connect" to connect to your PokePal device

### Trading Pokemon

1. Connect PokePal to your Game Boy via link cable
2. Power on your Game Boy with a Pokemon game
3. Go to the Cable Club Trade Center
4. PokePal will appear as a trading partner
5. Select and trade your Pokemon
6. View it in the web interface!

## How It Works

1. The RP2040 firmware implements the Game Boy link cable protocol
2. When you initiate a trade in a Pokemon game, the device acts as a trading partner
3. Pokemon data is stored in the RP2040's flash memory
4. When connected to your PC, the web app reads and displays your stored Pokemon
5. You can select Pokemon to trade back into your games

## Documentation

- [Building Guide](docs/BUILDING.md) - Complete build instructions for firmware and PC app
- [User Guide](docs/USER_GUIDE.md) - How to use PokePal and manage your Pokemon
- [Technical Documentation](docs/TECHNICAL.md) - Architecture, protocols, and implementation details

## Storage Capacity

PokePal can store up to **15,000 Pokemon** in its onboard flash memory! Each Pokemon is stored with:
- Complete Pokemon data (species, level, stats, moves)
- Original Trainer information
- Nickname
- Generation tag (Gen 1 or Gen 2)
- Timestamp of when it was stored

## Features in Detail

### Current Features
- ✅ Trade Pokemon from Gen 1 games to device
- ✅ Trade Pokemon from Gen 2 games to device
- ✅ Store thousands of Pokemon in flash memory
- ✅ Web interface for viewing Pokemon
- ✅ Search and filter Pokemon by name, OT, or generation
- ✅ Detailed Pokemon information display
- ✅ Delete Pokemon from storage
- ✅ Box organization system
- ✅ USB/Serial communication protocol

### Planned Features
- ⏳ Trade Pokemon back to games
- ⏳ Enhanced stats display (IVs, EVs)
- ⏳ Move information and descriptions
- ⏳ Shiny Pokemon detection
- ⏳ Export/import Pokemon data
- ⏳ Support for Gen 3 games
- ⏳ Battle stats calculator
- ⏳ Pokemon comparison tool

## Technical Highlights

- **RP2040 Microcontroller**: Fast dual-core ARM processor
- **2MB Flash Storage**: Non-volatile storage for Pokemon data
- **USB Serial Interface**: Simple text-based protocol
- **Flask Web Server**: RESTful API for Pokemon management
- **Responsive Web UI**: Works on desktop and mobile browsers
- **Game Boy Link Protocol**: Full implementation of trade protocol

## Screenshots

![Web Interface](docs/screenshot-placeholder.png)
*The PokePal web interface showing your Pokemon collection*

## Compatibility

### Supported Games
- ✅ Pokemon Red (Gen 1)
- ✅ Pokemon Blue (Gen 1)
- ✅ Pokemon Yellow (Gen 1)
- ✅ Pokemon Gold (Gen 2)
- ✅ Pokemon Silver (Gen 2)
- ✅ Pokemon Crystal (Gen 2)

### Supported Hardware
- Game Boy Color
- Game Boy Advance (playing GB/GBC games)
- Game Boy Advance SP (playing GB/GBC games)
- FPGBC (FPGA-based Game Boy Color)
- ModRetro Chromatic

### Not Currently Supported
- ❌ Game Boy Advance games (Gen 3)
- ❌ Nintendo DS games (Gen 4+)
- ❌ Emulators (planned for future)

## Contributing

Contributions are welcome! Areas where help is needed:
- Testing with different Game Boy hardware
- Implementing bidirectional trading (Pokemon → Game)
- Adding support for Gen 3 games
- Improving the PIO link cable implementation
- UI/UX improvements for the web interface
- Additional Pokemon data decoding features

## Troubleshooting

Common issues and solutions:

**Trade doesn't work**
- Ensure link cable is properly connected
- Check that device is powered on (LED should be visible)
- Try restarting both Game Boy and PokePal

**Cannot connect to device**
- Make sure device is connected via USB
- On Linux, add yourself to the `dialout` group
- Check that port 5000 is not blocked by firewall

See [User Guide](docs/USER_GUIDE.md) for more troubleshooting tips.

## License

GPL-3.0 (matching the upstream gb-link-firmware project)

This project is open source and free to use, modify, and distribute under the terms of the GPL-3.0 license.

## Credits

- Based on [stacksmashing's gb-link-firmware](https://github.com/stacksmashing/gb-link-firmware)
- Hardware design by [weimanc](https://github.com/weimanc/game-boy-zero-link-board)
- Pokemon data structure documentation from [Bulbapedia](https://bulbapedia.bulbagarden.net/)
- Inspired by Pokemon Home and the desire for an offline, personal Pokemon storage solution

## Disclaimer

PokePal is a fan project and is not affiliated with Nintendo, Game Freak, or The Pokemon Company. All Pokemon names and data structures are property of their respective owners.
