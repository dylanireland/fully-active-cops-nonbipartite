#!/bin/sh
# Compiles check.cpp and solves the games on the small blowups, about one second.
# The line for m=3 n=4 t=2 with two fully active cops (LOSE) is the example with 24 vertices.
set -e
c++ -O2 -std=c++17 -o check check.cpp
for game in "3 3 1 1 0" "3 3 2 1 0" "3 3 3 1 0" "3 3 1 2 0" "3 3 2 2 0" "3 3 3 2 0" "3 3 4 2 0" \
            "3 3 1 2 1" "3 3 2 1 1" "3 3 2 2 1" "3 3 3 2 1" "3 3 4 2 1" "3 3 2 3 1" "3 3 1 2 2" "3 3 1 3 2" \
            "3 4 2 1 0" "3 4 2 2 0" "3 4 2 2 1" "3 4 2 3 1"; do
  ./check $game
done
