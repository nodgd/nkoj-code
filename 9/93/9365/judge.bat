@echo off
g++ my-2.cpp -o my-1.exe -O2
my-1.exe < input.txt > output.txt
spj_lemon.exe input.txt output.txt output.txt 10 spj_sco.out spj_rep.out
