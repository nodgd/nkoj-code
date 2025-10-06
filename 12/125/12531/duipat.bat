@echo off
g++ gen_one.cpp -o gen_one.exe -O2 -Wl,--stack=524288000
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=524288000
g++ my-2.cpp -o my-2.exe -O2 -Wl,--stack=524288000
:loop
gen_one.exe 
my-1.exe < 1.in > my-1.out
my-2.exe < 1.in > my-2.out
fc my-1.out my-2.out
if not errorlevel 1 goto loop
