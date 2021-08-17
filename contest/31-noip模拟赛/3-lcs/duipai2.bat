@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=262144000
g++ hdhd.cpp -o hdhd.exe -O2 -Wl,--stack=262144000
:loop
gen.exe
my-1.exe < datax.in > my-1.out 
hdhd.exe < datax.in > hdhd.out
fc my-1.out hdhd.out
if not errorlevel 1 goto loop
