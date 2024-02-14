@echo off
g++ gen.cpp -o gen.exe -O2 -Wl,--stack=524288000
g++ std.cpp -o std.exe -O2 -Wl,--stack=524288000
g++ zqs.cpp -o zqs.exe -O2 -Wl,--stack=524288000
:loop
gen.exe > 1.in
std.exe < 1.in > std.out
zqs.exe < 1.in > zqs.out
fc std.out zqs.out
if not errorlevel 1 goto loop
