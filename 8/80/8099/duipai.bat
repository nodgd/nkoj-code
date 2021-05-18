@echo off
g++ gen.cpp -o gen.exe
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=262144000
g++ spj_lemon.cpp -o spj_lemon.exe -Wl,--stack=262144000
:loop
gen.exe
my-1.exe < datax.in > my-1.out
spj_lemon.exe datax.in my-1.out xxx 10 spj_sco.out spj_rep.out
fc spj_sco.out spj_sco.ans
if not errorlevel 1 goto loop
