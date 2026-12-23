#!/bin/bash
set -e
# Update any submodules recursively
git submodule update --init --recursive

# Resolve the NDK selected by qpm2.json before restoring headers and libraries.
qpm2 config ndk-path /ndk/
qpm2 ndk resolve -d
qpm2 restore
