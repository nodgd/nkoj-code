@echo off
g++ gen_extra.cpp -o gen_extra.exe -O2 && gen_extra.exe > 1.in
@REM g++ hdhd.cpp -o hdhd.exe -O2
@REM g++ rqoi.cpp -o rqoi.exe -O2
@REM g++ zqs.cpp -o zqs.exe -O2
hdhd.exe < 1.in > hdhd.out
rqoi.exe < 1.in > rqoi.out
zqs.exe < 1.in > zqs.out
cat hdhd.out
cat rqoi.out 
cat zqs.out