@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe -Wl,--stack=262144000
g++ my-baoli.cpp -o my-baoli.exe -Wl,--stack=262144000
:loop
gen.exe
my-1.exe < data/data9.in > my-1.out
my-baoli.exe < data/data9.in > my-baoli.out
fc my-1.out my-baoli.out
if not errorlevel 1 goto loop

