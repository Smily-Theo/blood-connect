#!/bin/sh
cd "$(dirname "$0")"
mkdir -p data
gcc main.c -o bloodconnect
./bloodconnect
