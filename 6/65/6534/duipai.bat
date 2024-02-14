@echo off
g++ gen_one.cpp -o gen_one.exe -O2
g++ my-1.cpp -o my-1.exe -O2
g++ rqoi.cpp -o rqoi.exe -O2
:loop
gen_one.exe > 1.in
my-1.exe < 1.in > my-1.out
rqoi.exe < 1.in > rqoi.out
fc my-1.out rqoi.out
if not errorlevel 1 goto loop

