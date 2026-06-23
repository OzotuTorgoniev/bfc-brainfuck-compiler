#!/bin/bash

set -e

echo "[1/4] building project..."
make clean
make

echo "[2/4] installing bfc..."

sudo cp dist/bfc /usr/local/bin/bfc
sudo chmod +x /usr/local/bin/bfc

echo "[3/4] verifying install..."
which bfc

echo "[4/4] done!"
echo ""
echo "usage:"
echo "  bfc file.bf output_name"
echo ""
echo "example:"
echo "  bfc hello.bf hello"
