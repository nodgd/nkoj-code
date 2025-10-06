#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1804e);
int pid;
char fn[1000];

const int MAX_N = 20 + 5;

int N, M;
char edge[MAX_N][MAX_N];
pair<int,int> e[MAX_N * MAX_N];

void gen_big(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    M = N * (N - 1) >> 1;
    if (pid >= 3) {
        M -= Rand() % min(M / 10, 20);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            edge[i][j] = 0;
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x == y || edge[x][y]);
        edge[x][y] = 1;
        edge[y][x] = 1;
        e[i] = make_pair(x, y);
    }
    
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_big(18);
    gen_big(20);
    gen_big(20);
    gen_big(20);
    gen_big(20);

    return 0;
}