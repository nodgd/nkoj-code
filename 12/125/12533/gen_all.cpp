#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(12533);
int pid;
char fn[1000];

typedef unsigned long long u64;
const int MAX_N = 200000 + 5;

void gen_one(int N, int M, int K) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");
    
    static u64 a[MAX_N], b[64], nb;
    memset(b, 0, sizeof(b));
    u64 mask = (1ull << M) - 1, vis = 0;
    for (nb = 0; nb < K; ) {
        u64 x = Rand() & mask;
        for (int i = M - 1; i >= 0; i --) {
            if (x >> i & 1) {
                if (!b[i]) {
                    b[i] = x;
                    vis |= 1ull << i;
                    nb ++;
                    break;
                } else {
                    x ^= b[i];
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        u64 x = Rand() & vis;
        a[i] = 0;
        for (int j = M - 1; j >= 0; j --) {
            if (x >> j & 1) {
                a[i] ^= b[j];
            }
        }
    }

    fprintf(fin, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%llu%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e5, 53, 10);
    gen_one(2e5, 53, 20);
    gen_one(2e5, 53, 30);
    gen_one(2e5, 53, 40);
    gen_one(2e5, 53, 45);
    gen_one(2e5, 53, 50);
    gen_one(2e5, 53, 53);
    return 0;
}