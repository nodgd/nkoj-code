@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe -Wl,--stack=256000000
g++ grh.cpp -o grh.exe -Wl,--stack=256000000
:loop
gen.exe
my-1.exe < datax.in > my-1.out
grh.exe < datax.in > grh.out
fc my-1.out grh.out
if not errorlevel 1 goto loop
