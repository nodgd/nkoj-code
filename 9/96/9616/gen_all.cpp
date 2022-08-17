#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9616);
int pid;
char fn[100];

const int MAX_N = 16 + 5;

int N, M;
int e[MAX_N][MAX_N];

void gen_one(int N_) {
    N = N_;
    M = N * (N - 1) / 2;
    if (N < 15) {
        M = Rand() % (M + 1);
    }
    M = min(M, 100);
    memset(e, 0, sizeof(e));
    int V = 1e9;

    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x == y || e[x][y]);
        e[x][y] = Rand() % V + 1;
        e[y][x] = e[x][y];
    }
    
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fprintf(f, "%d%c", e[i][j], j < N ? ' ' : '\n');
        }
    }
    fclose(f);
}

int main() {
    gen_one(1);
    gen_one(2);
    gen_one(3);
    gen_one(4);
    gen_one(6);
    gen_one(8);
    gen_one(10);
    gen_one(14);
    gen_one(15);
    gen_one(16);
    return 0;
}