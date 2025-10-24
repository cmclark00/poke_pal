# PokePal User Guide

Welcome to PokePal! This guide will help you get started with your personal Pokemon storage device.

## Quick Start

1. Flash the firmware to your RP2040-Zero (see BUILDING.md)
2. Connect the device to your Game Boy via link cable
3. Connect the device to your PC via USB
4. Run the PC application
5. Start trading Pokemon!

## Trading Pokemon to PokePal

### From Pokemon Red/Blue/Yellow (Gen 1)

1. Ensure PokePal is connected to your Game Boy Color via link cable
2. Power on your Game Boy with Pokemon Red/Blue/Yellow
3. Go to a Pokemon Center
4. Talk to the person at the Cable Club counter (upstairs)
5. Select "Trade Center"
6. PokePal will appear as a trading partner
7. Select the Pokemon you want to transfer
8. Complete the trade
9. The Pokemon will be stored in PokePal's memory

### From Pokemon Gold/Silver/Crystal (Gen 2)

1. Connect PokePal to your Game Boy Color via link cable
2. Power on your Game Boy with Pokemon Gold/Silver/Crystal
3. Go to a Pokemon Center
4. Go upstairs to the Cable Club
5. Select "Trade Center"
6. PokePal will appear as a trading partner
7. Select the Pokemon you want to transfer
8. Complete the trade
9. The Pokemon will be saved to PokePal

## Viewing Your Pokemon on PC

### Connecting to PokePal

1. Connect PokePal to your PC via USB
2. Start the PC application:
   ```bash
   cd pc-app/backend
   python server.py
   ```
3. Open your web browser to `http://localhost:5000`
4. Click "Connect" - the device should be found automatically
5. Your stored Pokemon will appear!

### Web Interface Features

#### Pokemon List View
- View all your stored Pokemon in a grid layout
- Each card shows:
  - Pokemon species and nickname
  - Level
  - Original Trainer (OT) name
  - Trainer ID
  - Generation (Gen 1 or Gen 2)
  - Experience points

#### Search and Filter
- **Search**: Type in the search box to find Pokemon by name, nickname, or OT name
- **Generation Filter**: Filter to show only Gen 1 or Gen 2 Pokemon
- **Refresh**: Reload the Pokemon list from the device

#### Pokemon Details
Click on any Pokemon card to see detailed information:
- Full species information
- Level and experience
- Nickname and OT name
- Trainer ID
- Generation-specific data:
  - Gen 2: Held item, friendship value
- Storage information (when it was stored)
- Delete option (with confirmation)

### Managing Your Collection

#### Deleting Pokemon
1. Click on a Pokemon to open the details view
2. Scroll down and click "Delete Pokemon"
3. Confirm the deletion
4. The Pokemon will be removed from storage

**Note**: Deleted Pokemon cannot be recovered! Make sure you want to delete before confirming.

#### Organizing Pokemon
- Pokemon are automatically organized by the order they were stored
- Use the search and filter features to find specific Pokemon
- Future versions will include box organization features

## Trading Pokemon Back to Games

### Retrieving Pokemon from PokePal

Currently, the firmware supports receiving Pokemon from games. Trading back to games is a planned feature that will be added in a future update.

**Workaround**: If you need to move a Pokemon back to a game, you can:
1. Use the web interface to view the Pokemon's data
2. Use external save editors or tools to manually add the Pokemon to a save file

## Storage Capacity

PokePal can store up to **15,000 Pokemon**!

The device uses 1MB of flash memory for Pokemon storage. Each stored Pokemon takes approximately 64 bytes (including metadata), allowing for massive collections.

## Tips and Best Practices

### Before Trading
- Make sure PokePal is powered and connected via USB (LED should be on)
- Ensure the link cable is properly connected
- Save your game before trading (just in case!)

### Organizing Your Collection
- Use consistent naming conventions for nicknamed Pokemon
- Keep track of which games your Pokemon came from
- Consider organizing Pokemon by generation or type

### Backup Recommendations
- The Pokemon data is stored in the RP2040's flash memory
- For critical Pokemon, consider backing up the entire flash memory
- Future versions may include export/import features

## Troubleshooting

### Trading Issues

**Trade doesn't start**
- Check that the link cable is properly connected
- Ensure PokePal is powered on (LED should be visible)
- Try restarting both the Game Boy and PokePal
- Make sure you're in the Trade Center, not the Colosseum

**Trade fails midway**
- This may indicate a link cable issue
- Check for loose connections
- The Pokemon should not be corrupted - try again

**Pokemon doesn't appear in web interface**
- Refresh the page
- Disconnect and reconnect to PokePal
- Check that the trade completed successfully in the game

### Web Interface Issues

**Cannot connect to device**
- Make sure PokePal is connected via USB
- Try unplugging and reconnecting
- Check that the server is running
- On Linux, ensure you have permissions (see BUILDING.md)

**Pokemon data looks wrong**
- This may indicate a storage corruption issue
- Try trading a new Pokemon to verify
- If the issue persists, you may need to format storage (WARNING: erases all data)

### General Issues

**Device not responding**
- Disconnect USB and link cable
- Wait 10 seconds
- Reconnect USB first, then link cable
- The LED should blink on startup

**LED not blinking**
- Device may not be programmed or needs reflashing
- Try flashing the firmware again (see BUILDING.md)

## Advanced Features

### USB Serial Commands

You can also interact with PokePal via serial terminal for debugging:

```bash
screen /dev/ttyACM0 115200
```

Available commands:
- `PING` - Test connection
- `INFO` - Get device info
- `LIST` - List all Pokemon slots
- `GET <slot>` - Get Pokemon data
- `DELETE <slot>` - Delete Pokemon
- `FORMAT` - Format storage (erases all data!)

Example:
```
PING
OK PONG

INFO
OK {"version":1,"count":5,"max":15000,"device":"PokePal"}

LIST
OK {"count":5,"slots":[0,1,2,3,4]}
```

## Safety and Warnings

### Data Safety
- Pokemon data is stored in non-volatile flash memory (survives power loss)
- However, always save your game after trading
- Consider keeping backup Pokemon in your games

### Hardware Safety
- Do not disconnect during an active trade
- Avoid static discharge when handling the board
- Use a quality USB cable to prevent power issues

### Trading Limitations
- You cannot trade Pokemon back to a game (yet)
- Only supports Gen 1 and Gen 2 games
- Does not support Game Boy Advance games

## Future Features

Planned features for future releases:
- Trading Pokemon back to games
- Box organization system
- Pokemon stats calculation
- Move information display
- Export/import Pokemon data
- Support for Gen 3 games (Ruby/Sapphire/Emerald)
- Shiny Pokemon detection and display
- Battle stats and IV calculator

## Getting Help

If you encounter issues:
1. Check the troubleshooting section above
2. Review BUILDING.md for setup issues
3. Open an issue on GitHub with:
   - Description of the problem
   - What you were trying to do
   - Any error messages
   - Your hardware setup

## Credits

PokePal is built on:
- [Game Boy Zero Link Board](https://github.com/weimanc/game-boy-zero-link-board) hardware
- Raspberry Pi Pico SDK
- Pokemon data structures from [Bulbapedia](https://bulbapedia.bulbagarden.net/)
