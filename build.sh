#!/usr/bin/env sh
set -eu

echo "================================="
echo "Typing Speed Game - Unix Build"
echo "================================="

if command -v make >/dev/null 2>&1; then
    make
else
    gcc src/main.c src/game.c src/ui.c src/utils.c src/audio.c -Isrc -std=c11 -Wall -Wextra -pedantic -O2 -o typing_speed_game -lraylib -lm -lpthread -ldl -lrt -lX11
fi

echo "Build complete"
