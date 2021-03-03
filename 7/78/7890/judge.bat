@echo off
gcc spj_lemon.c -o spj_lemon.exe
g++ my-1.cpp -o my-1.exe
my-1.exe < datax.in > my-1.out
spj_lemon.exe datax.in my-1.out datax.out 10 spj.out spj.log
