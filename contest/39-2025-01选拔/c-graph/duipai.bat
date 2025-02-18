@echo off
g++ gen.cpp -o gen.exe -O2
g++ my-1.cpp -o my-1.exe -O2 -Wl,--stack=524288000
g++ my-2.cpp -o my-2.exe -O2 -Wl,--stack=524288000
echo "g++ my-baoli.cpp -o my-baoli.exe -O2 -Wl,--stack=524288000"
:loop
gen.exe > datax.in
my-1.exe < datax.in > my-1.out
my-2.exe < datax.in > my-2.out
echo "my-baoli.exe < datax.in > my-baoli.out"
fc my-1.out my-2.out
if not errorlevel 1 goto loop

