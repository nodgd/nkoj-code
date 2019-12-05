@echo off
:loop
gen.exe
my-2.exe < datax.in > my-2.out
xbox.exe < datax.in > xbox.out
fc my-2.out xbox.out
if not errorlevel 1 goto loop
