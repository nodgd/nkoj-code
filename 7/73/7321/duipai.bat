@echo off
g++ my-1.cpp -o my-1.exe
g++ wx.cpp -o wx.exe
g++ gen.cpp -o gen.exe
:loop
gen.exe
my-1.exe < datax.in > my-1.out
wx.exe < datax.in > wx.out
fc my-1.out wx.out
if not errorlevel 1 goto loop
