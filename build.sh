#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT_DIR"

PYTHON_BIN="${PYTHON_BIN:-python}"
PLATFORMIO_CMD="${PLATFORMIO_CMD:-$PYTHON_BIN -m platformio}"

log() {
  echo "[build] $*"
}

fail() {
  echo "[build] ERROR: $*" >&2
  exit 1
}

log "Starting Radiowecker build"

if ! command -v "$PYTHON_BIN" >/dev/null 2>&1; then
  fail "Python was not found in PATH"
fi

log "Ensuring virtual environment exists"
if [ ! -x "$ROOT_DIR/.venv/Scripts/python.exe" ] && [ ! -x "$ROOT_DIR/.venv/bin/python" ]; then
  log "Creating virtual environment"
  "$PYTHON_BIN" -m venv "$ROOT_DIR/.venv"
fi

if [ -x "$ROOT_DIR/.venv/Scripts/python.exe" ]; then
  VENV_PYTHON="$ROOT_DIR/.venv/Scripts/python.exe"
elif [ -x "$ROOT_DIR/.venv/bin/python" ]; then
  VENV_PYTHON="$ROOT_DIR/.venv/bin/python"
else
  fail "Virtual environment Python executable not found"
fi

log "Installing missing Python dependencies"
"$VENV_PYTHON" -m pip install --upgrade pip >/dev/null
"$VENV_PYTHON" -m pip install platformio intelhex >/dev/null

log "Verifying PlatformIO availability"
"$VENV_PYTHON" -m platformio --version >/dev/null

log "Running PlatformIO build"
"$VENV_PYTHON" -m platformio run

log "Build completed successfully"
