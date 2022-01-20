@echo off
my-1.exe < datax.in > my-1.out
std.exe < datax.in > std.out
fc my-1.out std.out
