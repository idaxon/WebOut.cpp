#!/bin/bash
set -e

echo "Compiling WebOut++..."
./build.sh

echo "Installing to /usr/local/bin..."
sudo cp webout /usr/local/bin/webout

echo "Installing headers to /usr/local/include..."
sudo cp include/webout.hpp /usr/local/include/webout.hpp
sudo cp include/webout.hpp /usr/local/include/webout++
# Also copy the alternate name if it exists, or just symlink
# We previously created include/webout++ as a copy

echo "Done! You can now use WebOut++ from any folder."
echo "Usage: webout <your_file.cpp>"
