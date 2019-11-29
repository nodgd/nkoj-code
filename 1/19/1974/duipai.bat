@echo off
:loop
gen.exe > datax.in
my-1.exe < datax.in > my-1.out
my-2.exe < datax.in > my-2.out
fc my-1.out my-2.out
if not errorlevel 1 goto loop
