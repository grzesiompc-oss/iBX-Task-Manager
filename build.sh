#!/bin/sh
set -eu
IBXTM_SOURCE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
exec python3 "$IBXTM_SOURCE/tools/build.py" "$@"
