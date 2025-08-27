#!/bin/bash

mkdir -p build
cd build

cmake ..

make

echo "assembly complete"