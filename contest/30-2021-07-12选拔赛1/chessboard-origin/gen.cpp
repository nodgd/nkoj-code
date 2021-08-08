#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;

int P, N;
char a[MAX_N][MAX_N];

void gen_one(int N_, int M = -1) {
    N = N_;
    if (M == -1) M = 1e6;
    static int r[MAX_N], c[MAX_N];
    for (int i = 1; i <= N; i ++) {
        r[i] = c[i] = 0;
        for (int j = 1; j <= N; j ++) {
            a[i][j] = '.';
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x = rand() % N + 1;
        int y = rand() % N + 1;
        if (a[x][y] == '.' && r[x] < N >> 1 && c[y] < N >> 1) {
            a[x][y] = '#', r[x] ++, c[y] ++;
        }
    }
    static char fn[100];
    sprintf(fn, "data/data%d.in", ++ P);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        a[i][N + 1] = 0;
        fprintf(f, "%s\n", a[i] + 1);
    }
    fclose(f);
}

int main() {
    gen_one(5);
    gen_one(7, 0);
    gen_one(15);
    gen_one(15);
    gen_one(175, 0);
    gen_one(185, 184);
    gen_one(195, 194);
    gen_one(199);
    gen_one(199);
    gen_one(199);
    return 0;
}
