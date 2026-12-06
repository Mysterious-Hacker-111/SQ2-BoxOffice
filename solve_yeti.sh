#!/bin/sh
set -eu

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
INPUT=${1:-"$SCRIPT_DIR/yeti_recovered"}
BIN=$(mktemp)
trap 'rm -f "$BIN"' EXIT HUP INT TERM

cc -O2 -std=c11 "$SCRIPT_DIR/solve_yeti.c" -o "$BIN"
"$BIN" "$INPUT"
