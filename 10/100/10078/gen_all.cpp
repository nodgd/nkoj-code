#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x100d);
int pid;
char fn[1000];

const int MAX_N = 700 + 5;
const int MAX_V = 700 * 700 + 5;

int N, M, V, E;
int fath[MAX_V];
int a[MAX_N][MAX_N];

int get_fath(int x) {
    return fath[x] == x ? x : fath[x] = get_fath(fath[x]);
}

void gen(int N_, string ty = "") {
    N = M = N_;
    if (++ pid & 1) {
        (Rand() & 1 ? N : M) -= Rand() % (N / 10);
    }
    sprintf(fn, "data/%d.in", pid);
    FILE *f = fopen(fn, "w");
    
    memset(a, 0, sizeof(a));
    V = N * M;
    for (int i = 0; i < V; i ++) {
        fath[i] = i;
    }
    const int dx[4] = {-1, 0, 1, 1}, dy[4] = {1, 1, 1, 0};
    for (int k = 1; k < V; k ++) {
        int x, y, d, xx, yy, u, v;
        do {
            x = Rand() % N;
            y = Rand() % M;
            d = Rand() % 4;
            xx = x + dx[d];
            yy = y + dy[d];
            if (xx >= N || xx < 0 || yy >= M || yy < 0) continue;
            if (a[x][y] >> d & 1) continue;
            if (ty == "h+v" && (d == 0 || d == 2)) continue;
            if (d == 0 && x > 0 && (a[x - 1][y] >> 2 & 1)) continue;
            if (d == 2 && x + 1 < N && (a[x + 1][y] >> 0 & 1)) continue;
            u = get_fath(x * M + y);
            v = get_fath(xx * M + yy);
            if (u == v) continue;
            break;
        } while (1);
        a[x][y] |= 1 << d;
        fath[u] = v;
    }
    if (ty != "tree") {
        int ecnt = V;
        if (ty == "h+v") ecnt >>= 2;
        for (int i = 1; i <= ecnt; i ++) {
            int x, y, d, xx, yy;
            do {
                x = Rand() % N;
                y = Rand() % M;
                d = Rand() % 4;
                xx = x + dx[d];
                yy = y + dy[d];
                if (xx >= N || xx < 0 || yy >= M || yy < 0) continue;
                if (a[x][y] >> d & 1) continue;
                if (ty == "h+v" && (d == 0 || d == 2)) continue;
                if (d == 0 && x > 0 && (a[x - 1][y] >> 2 & 1)) continue;
                if (d == 2 && x + 1 < N && (a[x + 1][y] >> 0 & 1)) continue;
                break;
            } while (1);
            a[x][y] |= 1 << d;
        }
    }

    fprintf(f, "%d %d\n", N, M);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            fprintf(f, "%x", a[i][j]);
        }
        fprintf(f, "\n");
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen(20);
    gen(20);
    gen(100);
    gen(100);
    gen(100);

    gen(100);
    gen(400, "tree");
    gen(400, "tree");
    gen(400, "tree");
    gen(400, "tree");

    gen(700, "h+v");
    gen(700, "h+v");
    gen(400);
    gen(400);
    gen(700);
    
    gen(700);
    gen(700);
    gen(700);
    gen(700);
    gen(700);

    return 0;
}
