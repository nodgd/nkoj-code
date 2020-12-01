@echo off
g++ my-1.cpp -o my-1.exe
my-1.exe < datax.in > my-1.out
g++ spj_lemon.cpp -o spj_lemon.exe
spj_lemon.exe datax.in my-1.out xxx 10 spj_sco.out spj_rep.out
code spj_rep.out
