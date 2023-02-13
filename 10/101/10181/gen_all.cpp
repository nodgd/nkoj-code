#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10181);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, W, Q;
int a[MAX_N];

void gen_one(int N_, int W_, int Q_, int Ty) {
    pid ++;
    FILE *f = fopen("datax.in", "w");

    N = N_, W = W_, Q = Q_;
    for (int i = 1; i <= N; i ++) a[i] = -1;
    set<int> sa;
    if (W == 5000) {
        for (int k = 1; k <= 10; k ++) {
            int x, l = Rand() % N + 1, r = l - 1, c = 0;
            do {
                x = Rand() % N;
            } while (sa.count(x));
            sa.insert(x);
            for (; c <= W * 2; ) {
                if (Rand() & 1) {
                    if (l > 1) c += a[-- l] == -1;
                } else {
                    if (r < N) c += a[++ r] == -1;
                }
            }
            for (int i = l; i <= r; i ++) {
                if (a[i] == -1 && Rand() % 100 < 60) {
                    a[i] = x;
                } 
            }
        }
    }
    if (W == 10) {
        for (int k = 1; k <= 2000; k ++) {
            int x, j;
            do {
                x = Rand() % N;
            } while (sa.count(x));
            sa.insert(x);
            for (int i = 1; i <= W * 1.5; i ++) {
                do {
                    j = Rand() % N + 1;
                } while (a[j] >= 0);
                a[j] = x;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (a[i] != -1) continue;
        if (i <= 10 || (Rand() & 1)) {
            do {
                a[i] = Rand() % N;
            } while (sa.count(a[i]) || sa.count(a[i] + N));
        } else {
            do {
                a[i] = Rand() % N;
            } while (!sa.count(a[i] + N));
        }
        sa.insert(a[i] + N);
    }

    fprintf(f, "%d %d %d %d\n", N, W, Q, 0);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        int k = Rand() % (r - l + 1) + 1;
        fprintf(f, "%d %d %d\n", l, r, k);
    }
    fclose(f);

    if (Ty == 0) {
        sprintf(fn, "cp datax.in data/%d.in", pid);
        system(fn);
        sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
        system(fn);
    } else {
        sprintf(fn, "std_trans.exe datax.in data/%d.in data/%d.out", pid, pid);
        system(fn);

    }

}

int main() {
    gen_one(1e5, 1e5, 1e5, 0);
    gen_one(1e5, 1e5, 1e5, 1);
    gen_one(1e5, 5000, 1e5, 0);
    gen_one(1e5, 5000, 1e5, 1);
    gen_one(1e5, 1, 1e5, 0);
    gen_one(1e5, 1, 1e5, 1);
    gen_one(1e5, 1, 1e5, 1);
    gen_one(1e5, 10, 1e5, 0);
    gen_one(1e5, 10, 1e5, 1);
    gen_one(1e5, 10, 1e5, 1);

    gen_one(10, 2, 10, 1);
    return 0;
}