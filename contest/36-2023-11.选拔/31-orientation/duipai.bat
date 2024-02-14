@echo off
g++ gen_one.cpp -o gen_one.exe -O2 -Wl,--stack=524288000
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=524288000
g++ spj_lemon.cpp -o spj_lemon.exe -O2 -Wl,--stack=524288000
:loop
gen_one.exe > datax.in
my-1.exe < datax.in > my-1.out
spj_lemon.exe datax.in my-1.out xxx 10 spj_sco.out spj_rep.out
fc spj_sco.out spj_sco_.out
if not errorlevel 1 goto loop
