@echo off
g++ gen.cpp -o gen.exe -O2
g++ spj_nkoj.cpp -o spj_nkoj.exe -O2
g++ std.cpp -o std.exe -O2
:loop
gen.exe
std.exe < input.txt > output.txt
spj_nkoj.exe > spj_nkoj.out
fc spj_nkoj.out spj_nkoj.ans
if not errorlevel 1 goto loop
