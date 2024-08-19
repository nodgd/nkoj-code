#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11089);
int pid;
char fn[1000];

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    static int a[1 << 20 | 5];
    int P = 998244353;
    if (Ty == "sum=n") {
        for (int i = 0; i < 1 << N; i ++) {
            a[i] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            int j = Rand() % (1 << N);
            a[j] ++;
        }
    } else {
        for (int i = 0; i < 1 << N; i ++) {
            a[i] = Rand() % P;
        }
    }

    fprintf(f, "%d\n", N);
    for (int i = 0; i < 1 << N; i ++) {
        fprintf(f, "%d%c", a[i], i + 1 < 1 << N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(4);
    gen_one(10);
    gen_one(16);
    gen_one(16, "sum=n");
    gen_one(20);
}