@echo off
:loop
gen.exe
my-1.exe < datax.in > my-1.out
cncncn1.exe < datax.in > cncncn1.out
fc my-1.out cncncn1.out
if not errorlevel 1 goto loop
