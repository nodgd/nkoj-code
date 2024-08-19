#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11088);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;


void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    long long V = 1e12;

    static int fa[MAX_N];
    static long long val[MAX_N];
    if (Ty == "rand") {
        for (int i = 2; i <= N; i ++) {
            if (i <= N / 2) {
                fa[i] = i - 1 - Rand() % 10;
                fa[i] = max(fa[i], 1);
            } else {
                fa[i] = Rand() % (i - 1) + 1;
            }
        }
    } else if (Ty == "bad") {
        int K = sqrt(N);
        for (int i = 2; i <= N; i ++) {
            if (i % K == 0) {
                fa[i] = ((i / K + 1 >> 1) - 1) * K + Rand() % (K * 2 / 3);
            } else {
                fa[i] = i - 1;
            }
            fa[i] = max(fa[i], 1);
        }
    } else if (Ty == "binary") {
        for (int i = 2; i <= N; i ++) {
            fa[i] = i >> 1;
        }
    } else if (Ty == "line") {
        for (int i = 2; i <= N; i ++) {
            fa[i] = i - 1;
        }
    } else if (Ty == "star") {
        for (int i = 2; i <= N; i ++) {
            fa[i] = 1;
        }
    } else {
        assert(0);
    }

    for (int i = 1; i <= N; i ++) {
        val[i] = V - Rand() % (V / 2);
        for (;val[i] > 1 && Rand() % 5 == 0; val[i] >>= 1);
        if (i <= 10) {
            for (;val[i] > 1 && Rand() % 5 == 0; val[i] >>= 1);
        }
        if (i <= 100) {
            for (;val[i] > 1 && Rand() % 5 == 0; val[i] >>= 1);
        }
    }
    

    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        assert(1 <= fa[i] && fa[i] < i);
        fprintf(f, "%d%c", fa[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        assert(1 <= val[i] && val[i] <= 1e12);
        fprintf(f, "%lld%c", val[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, "rand");
    
    gen_one(100, "rand");

    gen_one(1000, "rand");

    gen_one(1e5, "rand");

    gen_one(5e5, "line");

    gen_one(5e5, "rand");
    gen_one(5e5, "bad");
    gen_one(5e5, "binary");
    gen_one(5e5, "star");
    return 0;
}