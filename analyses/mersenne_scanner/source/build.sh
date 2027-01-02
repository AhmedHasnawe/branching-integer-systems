#!/bin/bash
# Build on Linux: apt install g++-mingw-w64-x86-64-posix gcc-mingw-w64-x86-64-posix
set -e
x86_64-w64-mingw32-windres app.rc app.o
x86_64-w64-mingw32-gcc-posix -O2 -c hyb.c -Dmain=hyb_main -include hybout.h -o hyb.o
x86_64-w64-mingw32-g++-posix -std=c++17 -O2 main.cpp hyb.o app.o -o MersenneScanner.exe -static -s -municode -mwindows -lcomctl32 -lcomdlg32 -lshell32
