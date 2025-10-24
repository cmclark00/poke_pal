#!/bin/bash
# Install ARM GCC Toolchain for RP2040 development

set -e

echo "======================================"
echo "Installing ARM GCC Toolchain"
echo "======================================"
echo ""

# Check if Homebrew is installed
if ! command -v brew &> /dev/null; then
    echo "Error: Homebrew is not installed!"
    echo "Please install Homebrew first: https://brew.sh"
    exit 1
fi

echo "Installing ARM GCC toolchain via Homebrew..."
brew install --cask gcc-arm-embedded

echo ""
echo "======================================"
echo "✓ ARM GCC Toolchain Installed!"
echo "======================================"
echo ""

# Verify installation
if command -v arm-none-eabi-gcc &> /dev/null; then
    echo "✓ arm-none-eabi-gcc found:"
    arm-none-eabi-gcc --version | head -n 1
    echo ""
    echo "You can now build the firmware!"
else
    echo "⚠ Warning: arm-none-eabi-gcc not found in PATH"
    echo "You may need to restart your terminal"
fi

echo ""
echo "Next steps:"
echo "  1. Restart your terminal (or open a new tab)"
echo "  2. cd firmware/build"
echo "  3. rm -rf *"
echo "  4. cmake .."
echo "  5. make"
echo ""
