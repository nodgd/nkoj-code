#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11653);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int p[MAX_N], w[MAX_N];
    static pair<int,int> e[MAX_N];
    int W = 1e9;

    for (int i = 2, j; i <= N; i ++) {
        if (Ty <= 2) {
            if (i <= N * 0.2) {
                j = i >> 1;
            } else if (i <= N * 0.4) {
                j = i - 1;
            } else if (i <= N * 0.6) {
                int n = N * 0.4;
                j = (i - n >> 1) + n;
                for (; j > n && Rand() % 5; j --);
            } else if (i <= N * 0.8) {
                j = Rand() % 200 ? i - 1 : Rand() % (N / 2) + 1;
            } else {
                j = Rand() % (i - 1) + 1;
            }
        } else if (Ty == 3) {
            if (i <= 100) {
                j = i - 1;
            } else if (Rand() % 10) {
                j = i - 1;
            } else {
                j = Rand() % 100 + 1;
            }
        }
        e[i - 1] = make_pair(j, i);
    }
    for (int i = 1; i <= N; i ++) {
        w[i] = Rand() % (W / 50) + 1;
        if (Rand() % 5 == 0 ^ Ty == 2) {
            w[i] = Rand() % W + 1;
        }
    }

    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", w[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() % 2) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5e4, 1);
    gen_one(2e5, 1);
    gen_one(5e5, 1);
    gen_one(5e5, 2);
    gen_one(5e5, 3);
}