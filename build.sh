#!/bin/bash
set -e

gcc -c tinyexpr.c -o tinyexpr.o
g++ main.cpp tinyexpr.o -o calc

echo "Kompilacja zakończona pomyślnie. Plik wykonywalny: ./calc"
