#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1019c);
int pid;
char fn[1000];

const int MAX_N = 400 + 5;

int N;
int a[MAX_N][MAX_N], b[MAX_N][MAX_N];

void gen_one(int N_, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    fprintf(f, "%d\n", N);
    memset(a, 0, sizeof(a));
    memset(b, 0, sizeof(b));
    for (int i = 2; i <= N; i ++) {
        int x = Rand() % (i - 1) + 1;
        int y = Rand() % (i - 1) + 1;
        a[x][i] = a[i][x] = 1;
        b[y][i] = b[i][y] = 1;
        for (int j = 1; j < i; j ++) {
            a[i][j] = a[j][i] = Rand() & 1;
            b[i][j] = b[j][i] = Rand() & 1;
            if (Ty == 1) b[i][j] = b[j][i] = 1;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fprintf(f, "%d", a[i][j]);
        }
        fprintf(f, "\n");
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fprintf(f, "%d", b[i][j]);
        }
        fprintf(f, "\n");
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(100, 1);
    gen_one(100);
    gen_one(400);

    pid = 100;
    gen_one(10);
    gen_one(100, 1);
    gen_one(100);

    return 0;
}