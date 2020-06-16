@echo off
g++ sthing.cpp -o sthing.exe -Wl,--stack=256000000
gcc spj.c -o spj.exe -Wl,--stack=256000000
g++ gen.cpp -o gen.exe
:loop
gen.exe
sthing.exe < INPUT.TXT > OUTPUT.TXT
spj.exe > spj.out
fc spj.out spj.1.out
if not errorlevel 1 goto loop
