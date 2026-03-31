#!/usr/bin/env bash

set -e

INSTALL_PREFIX="${HOME}/.local"
PLASMOID_DIR="${INSTALL_PREFIX}/share/plasma/plasmoids/org.kde.plasma.helloworld"
DBUS_SERVICE_DIR="${INSTALL_PREFIX}/share/dbus-1/services"

echo "Installing Hello World plasmoid (Python)..."

# Create directories
mkdir -p "${PLASMOID_DIR}/contents/ui"
mkdir -p "${PLASMOID_DIR}/contents/code"
mkdir -p "${DBUS_SERVICE_DIR}"

# Install plasmoid files
cp metadata.json "${PLASMOID_DIR}/"
cp contents/ui/main.qml "${PLASMOID_DIR}/contents/ui/"
cp contents/code/hello_world_service.py "${PLASMOID_DIR}/contents/code/"

# Make the Python service executable
chmod +x "${PLASMOID_DIR}/contents/code/hello_world_service.py"

# Install DBus activation file
cp org.kde.plasma.helloworld.service "${DBUS_SERVICE_DIR}/"

echo "Done! Test with:"
echo "  plasmoidviewer -a org.kde.plasma.helloworld"
