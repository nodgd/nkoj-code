#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(12532);
int pid;
char fn[1000];

typedef unsigned long long u64;
const int MAX_N = 500000 + 5;

void gen_one(int N, int Q, int M, string Ty) {
    assert(Ty.size() == 3);
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static u64 b[70], mask, vis;
    static int q[MAX_N], nb;
    mask = M == 32 ? (u64)~0u : ~0ull;

    for (int i = 1; i <= Q; i ++) {
        q[i] = Rand() % 2 ? 1 : 3;
    }
    for (int i = 1, j; i <= Q / 20; i ++) {
        do {
            j = Rand() % Q + 1; 
            if (i <= 8) j = (i - 1) * 10 + 1;
        } while (q[j] == 2);
        q[j] = i <= M ? 4 : 2;
    }

    fprintf(fin, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        u64 a = Rand() & mask;
        fprintf(fin, "%llu%c", a, i < N ? ' ' : '\n');
    }
    memset(b, 0, sizeof(b));
    nb = 0, vis = 0;
    for (int i = 1; i <= Q; i ++) {
        if (q[i] == 1) {
            int x = Rand() % N + 1;
            u64 v = Rand() & mask;
            fprintf(fin, "1 %d %llu\n", x, v);
        } else if (q[i] == 3) {
            int l = Rand() % N + 1;
            int r = Rand() % N + 1;
            if (l > r) swap(l, r);
            fprintf(fin, "3 %d %d\n", l, r);
        } else if (q[i] == 2) {
            u64 x = Rand() & vis, y = 0;
            for (int j = M - 1; j >= 0; j --) {
                if (x >> j & 1) y ^= b[j];
            }
            fprintf(fin, "2 %llu\n", y);
        } else {
            u64 x, y;
            do {
                x = y = Rand() & mask;
                for (int j = M - 1; j >= 0; j --) {
                    x = min(x, x ^ b[j]);
                }
            } while (!x);
            fprintf(fin, "2 %llu\n", y);
            for (int j = M - 1; j >= 0; j --) {
                if (y >> j & 1) {
                    if (!b[j]) {
                        b[j] = y;
                        nb ++;
                        fprintf(stderr, "%d %d\n", nb, i);
                        vis |= 1ull << j;
                        break;
                    } else {
                        y ^= b[j];
                    }
                }
            }
        }
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e3, 2e3, 32, "   ");
    gen_one(5e5, 1e5, 64, "AB ");
    gen_one(5e5, 1e5, 64, " B ");
    gen_one(1e5, 1e5, 32, "A C");
    gen_one(5e5, 1e5, 64, "A C");
    gen_one(1e5, 1e5, 32, "   ");
    gen_one(5e5, 1e5, 64, "   ");
    return 0;
}