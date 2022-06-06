del *.txt
g++ gen1.cpp -o gen1.exe -O2
g++ spj1.cpp -o spj1.exe -O2
g++ gen2.cpp -o gen2.exe -O2
g++ spj2.cpp -o spj2.exe -O2
g++ my-1.cpp -o my-1.exe -O2

gen1.exe > input.txt
my-1.exe < input.txt > output.txt
spj1.exe > spj1_sco.txt
gen2.exe > input.txt
my-1.exe < input.txt > output.txt
spj2.exe > spj2_sco.txt
