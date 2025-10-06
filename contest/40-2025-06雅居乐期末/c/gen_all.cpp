#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x40000c);
int pid;
char fn[1000];


void gen_one(int N, int M, int K) {
    sprintf(fn, "data/c%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");
    
    fprintf(fin, "%d %d %d\n", N, M, K);
    for (int i = 1; i <= K; i ++) {
        int x = Rand() % N + 1;
        int y = Rand() % M + 1;
        char c = Rand() % 26 + 'a';
        char d = "RLUD"[Rand() % 4];
        fprintf(fin, "%d %d %c %c\n", x, y, c, d);
    }
    fclose(fin);
    sprintf(fn, "my-1.exe < data/c%d.in > data/c%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 1, 1);
    gen_one(1, 1, 50);
    gen_one(50, 1, 50);
    gen_one(1, 50, 50);
    gen_one(5, 5, 50);
    gen_one(15, 15, 50);
    gen_one(34, 33, 50);
    gen_one(46, 50, 50);
    gen_one(50, 47, 50);
    gen_one(50, 50, 50);
}