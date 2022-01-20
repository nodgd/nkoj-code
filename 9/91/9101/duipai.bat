@echo off
g++ gen2.cpp -o gen2.exe -O2
g++ std1.cpp -o std1.exe -O2 -Wl,--stack=262144000
g++ xym2.cpp -o xym.exe -O2 -Wl,--stack=262144000
g++ checker.cpp -o checker.exe -O2
:loop
gen2.exe
std1.exe < datax.in > std1.out
xym.exe < datax.in > xym.out
checker.exe std1.out xym.out > checker.out
fc checker.out checker_ok.out
if not errorlevel 1 goto loop
