#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11651);
int pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static vector<int> a[MAX_N];
    for (int i = 0; i < N; i ++) {
        a[i].clear();
    }
    for (int i = 0; i < N; i ++) {
        int ty = i == 0 || Rand() % 10 == 0;
        if (N == 2 && i == 1) ty = 0;
        if (ty) {
            a[i].resize(M);
            for (int j = 0; j < M; j ++) {
                a[i][j] = Rand() & 1;
            }
        } else {
            int p = Rand() % i;
            a[i] = a[p];
            int k = Rand() % M + 1;
            if (i == 1) k = 123;
            for (int d = 1; d <= k; d <<= 1) {
                if (d & k) {
                    for (int j = d; j < M; j ++) {
                        a[i][j] ^= a[i][j - d];
                    }
                }
            }
        }
    }
    if (N > 2) {
        a[0].clear();
        a[0].resize(M, 0);
    }
    if (N == 2) {
        swap(a[0], a[1]);
    } else {
        shuffle(a, a + N, Rand);
    }

    printf("pid=%d, N=%d, M=%d\n", pid, N, M);
    fprintf(f, "%d %d\n", N, M);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            fprintf(f, "%d%c", a[i][j], j + 1 < M ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 1);
    gen_one(1, 100);
    gen_one(100, 1);
    gen_one(100, 100);

    gen_one(2, 500000);
    gen_one(200, 5000);
    gen_one(5000, 200);
    gen_one(500000, 2);
}