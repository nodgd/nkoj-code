#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11332);
int pid;
char fn[1000];

void gen_one(int N, int M, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int B = Rand() % (N / 2) + N / 4;
    if (Ty == "B=0") B = 0;
    fprintf(f, "%d %d %d\n", N, M, B);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % (1 << M);
        fprintf(f, "%d\n", a);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(20, 20);
    gen_one(300, 10);
    gen_one(3000, 20);
    gen_one(1e6, 20, "B=0");
    gen_one(1e6, 11);
    gen_one(1e6, 20);
    return 0;
}