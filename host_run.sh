#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

cmake --preset desktop-qt6
cmake --build --preset desktop-qt6

APP_PATH="./build/app_qt_rpi_camera_monitor"

if [[ ! -x "$APP_PATH" ]]; then
    echo "Executable not found: $APP_PATH" >&2
    exit 1
fi

"$APP_PATH"
