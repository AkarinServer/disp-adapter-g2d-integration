#!/bin/bash
# Script to apply fbturbo patch

set -e

if [ $# -lt 1 ]; then
    echo "Usage: $0 <fbturbo-source-directory>"
    exit 1
fi

FBTURBO_DIR="$1"
PATCH_FILE="$(dirname "$0")/sunxi_disp.patch"

if [ ! -d "$FBTURBO_DIR" ]; then
    echo "Error: fbturbo source directory not found: $FBTURBO_DIR"
    exit 1
fi

if [ ! -f "$PATCH_FILE" ]; then
    echo "Error: patch file not found: $PATCH_FILE"
    exit 1
fi

echo "Applying patch to $FBTURBO_DIR..."
cd "$FBTURBO_DIR"
patch -p1 < "$PATCH_FILE"

if [ $? -eq 0 ]; then
    echo "Patch applied successfully!"
else
    echo "Patch application failed!"
    exit 1
fi
