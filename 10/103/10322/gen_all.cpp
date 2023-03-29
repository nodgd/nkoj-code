#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10322);
int pid;
char fn[1000];

const int MAX_N = 30 + 5;
const int MAX_M = 435 + 5;

int N, M, K;
int edge[MAX_N][MAX_N];
pair<int,int> e[MAX_M];

void gen_one(int N_, int M_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    M = M_;
    K = 1;
    for (int i = 1, m = M; m > 0; i ++) {
        K ++, m -= i;
    }
    if (~pid & 1) {
        int Kmax = 1e9;
        K = Rand() % (Kmax - K + 1) + K;
    } else if (Rand() & 1) {
        K = Rand() % K + 1;
    }

    fprintf(f, "%d %d %d\n", N, M, K);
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
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);

    sprintf(fn, "std2.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 0);
    gen_one(1, 0);
    gen_one(2, 0);
    gen_one(2, 0);
    gen_one(2, 1);
    gen_one(2, 1);
    gen_one(3, 0);
    gen_one(3, 0);
    gen_one(3, 1);
    gen_one(3, 1);
    gen_one(3, 2);
    gen_one(3, 2);
    gen_one(3, 3);
    gen_one(3, 3);
    gen_one(10, 0);
    gen_one(10, 0);
    gen_one(10, 10);
    gen_one(10, 10);
    gen_one(10, 20);
    gen_one(10, 20);
    gen_one(10, 25);
    gen_one(10, 25);
    gen_one(10, 25);
    gen_one(10, 25);
    gen_one(10, 30);
    gen_one(10, 30);
    gen_one(10, 30);
    gen_one(10, 30);
    gen_one(30, 0);
    gen_one(30, 0);
    gen_one(30, 1);
    gen_one(30, 1);
    gen_one(30, 5);
    gen_one(30, 5);
    gen_one(30, 10);
    gen_one(30, 10);
    gen_one(30, 15);
    gen_one(30, 15);
    gen_one(30, 25);
    gen_one(30, 25);
    gen_one(30, 25);
    gen_one(30, 25);
    gen_one(30, 30);
    gen_one(30, 30);
    gen_one(30, 30);
    gen_one(30, 30);
    gen_one(30, 30);
    gen_one(30, 30);
    gen_one(30, 30);
    gen_one(30, 30);
    return 0;
}