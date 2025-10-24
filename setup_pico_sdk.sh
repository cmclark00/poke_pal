#!/bin/bash
# PokePal - Pico SDK Setup Script

set -e

echo "======================================"
echo "PokePal - Pico SDK Setup"
echo "======================================"
echo ""

# Determine installation directory
INSTALL_DIR="${HOME}/pico"
SDK_DIR="${INSTALL_DIR}/pico-sdk"

echo "This script will:"
echo "  1. Install Pico SDK to: ${SDK_DIR}"
echo "  2. Set up environment variables"
echo "  3. Install required dependencies (if needed)"
echo ""
read -p "Continue? (y/n) " -n 1 -r
echo ""

if [[ ! $REPLY =~ ^[Yy]$ ]]; then
    echo "Setup cancelled."
    exit 1
fi

# Create installation directory
mkdir -p "${INSTALL_DIR}"
cd "${INSTALL_DIR}"

# Check if SDK already exists
if [ -d "${SDK_DIR}" ]; then
    echo "Pico SDK already exists at ${SDK_DIR}"
    read -p "Re-download? (y/n) " -n 1 -r
    echo ""
    if [[ $REPLY =~ ^[Yy]$ ]]; then
        rm -rf "${SDK_DIR}"
    else
        echo "Using existing SDK..."
    fi
fi

# Clone Pico SDK if needed
if [ ! -d "${SDK_DIR}" ]; then
    echo "Downloading Pico SDK..."
    git clone https://github.com/raspberrypi/pico-sdk.git
    cd pico-sdk
    git submodule update --init
    echo "✓ Pico SDK downloaded"
else
    cd pico-sdk
fi

# Add to shell profile
SHELL_PROFILE=""
if [ -f "${HOME}/.zshrc" ]; then
    SHELL_PROFILE="${HOME}/.zshrc"
elif [ -f "${HOME}/.bashrc" ]; then
    SHELL_PROFILE="${HOME}/.bashrc"
elif [ -f "${HOME}/.bash_profile" ]; then
    SHELL_PROFILE="${HOME}/.bash_profile"
fi

if [ -n "${SHELL_PROFILE}" ]; then
    echo ""
    echo "Adding PICO_SDK_PATH to ${SHELL_PROFILE}"

    # Check if already added
    if grep -q "PICO_SDK_PATH" "${SHELL_PROFILE}"; then
        echo "PICO_SDK_PATH already set in ${SHELL_PROFILE}"
    else
        echo "" >> "${SHELL_PROFILE}"
        echo "# Pico SDK for PokePal" >> "${SHELL_PROFILE}"
        echo "export PICO_SDK_PATH=\"${SDK_DIR}\"" >> "${SHELL_PROFILE}"
        echo "✓ Added PICO_SDK_PATH to ${SHELL_PROFILE}"
    fi
fi

# Set for current session
export PICO_SDK_PATH="${SDK_DIR}"

echo ""
echo "======================================"
echo "✓ Pico SDK Setup Complete!"
echo "======================================"
echo ""
echo "SDK Location: ${SDK_DIR}"
echo ""
echo "For this session, run:"
echo "  export PICO_SDK_PATH=\"${SDK_DIR}\""
echo ""
echo "For future sessions, it's been added to ${SHELL_PROFILE}"
echo "Restart your terminal or run: source ${SHELL_PROFILE}"
echo ""
echo "You can now build PokePal:"
echo "  cd firmware/build"
echo "  cmake .."
echo "  make"
echo ""
