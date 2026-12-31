#!/bin/bash
# Build on Linux: apt install g++-mingw-w64-x86-64-posix libboost-dev ; BOOST = folder that contains boost/
set -e; BOOST=${BOOST:-/tmp/boostinc}; [ -d "$BOOST/boost" ] || { mkdir -p "$BOOST"; ln -s /usr/include/boost "$BOOST/boost"; }
x86_64-w64-mingw32-windres app.rc app.o
x86_64-w64-mingw32-g++-posix -std=c++17 -O2 -I"$BOOST" main.cpp app.o -o RelationInjectionScanner.exe -static -s -municode -mwindows -lcomctl32 -lcomdlg32 -lshell32
# Linux test driver (same core): g++ -O2 -std=c++17 -o cli cli.cpp -lpthread ; ./cli a b L sign native methods(e.g. 111)
