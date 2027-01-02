#!/bin/bash
# Build on Linux: apt install g++-mingw-w64-x86-64-posix gcc-mingw-w64-x86-64-posix libboost-dev
set -e; BOOST=${BOOST:-/tmp/boostinc}; [ -d "$BOOST/boost" ] || { mkdir -p "$BOOST"; ln -s /usr/include/boost "$BOOST/boost"; }
x86_64-w64-mingw32-windres app.rc app.o
x86_64-w64-mingw32-gcc-posix -O2 -c hyb.c -Dmain=hyb_main -include hybout.h -o hyb.o
x86_64-w64-mingw32-g++-posix -std=c++17 -O2 -I"$BOOST" main.cpp hyb.o app.o -o HybridNucleiScanner.exe -static -s -municode -mwindows -lcomctl32 -lcomdlg32 -lshell32
# Linux test driver (same report core): gcc -O2 -o hyb hyb.c -lm ; g++ -O2 -std=c++17 -o nrep nrep_cli.cpp ; ./hyb a b b sign L | ./nrep
