@echo off
g++ gen.cpp -o gen.exe
g++ my-4.cpp -o my-4.exe -Wl,--stack=256000000
g++ my-5.cpp -o my-5.exe -Wl,--stack=256000000
:loop
gen.exe
my-4.exe < datax.in > my-4.out
my-5.exe < datax.in > my-5.out
fc my-4.out my-5.out
if not errorlevel 1 goto loop
