@echo off
g++ gen_hack.cpp -o gen_hack.exe -O2 && gen_hack.exe
g++ std.cpp -o std.exe && std.exe < hack.in > std.out
g++ judge.cpp -o judge.exe && judge.exe hack.out std.out
g++ my-4.cpp -o my-4.exe && my-4.exe < hack.in > my-4.out
g++ judge.cpp -o judge.exe && judge.exe hack.out my-4.out
