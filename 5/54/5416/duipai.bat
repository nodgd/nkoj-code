@echo off
:loop
gen2.exe
my-1.exe < datax2.in > my-1.out
std.exe < datax2.in > std.out
fc my-1.out std.out
if not errorlevel 1 goto loop
