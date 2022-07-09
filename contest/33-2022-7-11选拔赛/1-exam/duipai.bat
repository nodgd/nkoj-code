@echo off
g++ gen.cpp -o gen.exe -O2
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=262144000
g++ my-wa.cpp -o my-wa.exe -O2 -Wl,--stack=262144000
g++ my-baoli.cpp -o my-baoli.exe -O2 -Wl,--stack=262144000
:loop
gen.exe > datax.in
my-1.exe < datax.in > my-1.out
my-wa.exe < datax.in > my-wa.out
my-baoli.exe < datax.in > my-baoli.out
fc my-1.out my-baoli.out
if not errorlevel 1 goto loop
