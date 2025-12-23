#!/bin/bash

# Exit immediately if a command fails
set -e

# Compile all files
echo "  "
echo "--- Welcome to SocialNet Simulator ---"
echo "   "
echo "Compiling..."
g++ -std=c++17 main.cpp -o social_network

# Run the program
echo "Running program..."
echo "---Start giving input---"
echo "   "
./social_network