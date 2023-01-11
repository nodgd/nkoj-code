@echo off
g++ gen.cpp -o gen.exe -O2
g++ my-1.cpp -o my-1.exe -O2
"g++ std.cpp -o std.exe -O2"
g++ spj_nkoj.cpp -o spj_nkoj.exe -O2
:loop
gen.exe > input.txt
my-1.exe < input.txt > output.txt
spj_nkoj.exe > spj.out
fc spj.out spj_ok.out
if not errorlevel 1 goto loop

