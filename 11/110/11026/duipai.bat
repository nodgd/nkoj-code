@echo off
g++ gen_ex.cpp -o gen_ex.exe -O2 
g++ hyx.cpp -o hyx.exe -O2 
g++ std.cpp -o std.exe -O2
:loop
gen_ex.exe > ex1.in
hyx.exe < ex1.in > hyx.out
std.exe < ex1.in > std.out
fc hyx.out std.out
if not errorlevel 1 goto loop
