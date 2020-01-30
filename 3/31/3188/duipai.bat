@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe -Wl,--stack=256000000
g++ my-baoli.cpp -o my-baoli.exe -Wl,--stack=256000000
:loop
gen.exe
my-1.exe < datax.in > my-1.out
my-baoli.exe < datax.in > my-baoli.out
fc my-1.out my-baoli.out
if not errorlevel 1 goto loop

