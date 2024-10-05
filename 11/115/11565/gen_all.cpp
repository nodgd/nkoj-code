#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11565);
int pid;
char fn[100];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int w[15][15];
    memset(w, 0, sizeof(w));
    int cnt = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (Rand() % 3 == 0) {
                w[i][j] = w[j][i] = 0;
            } else {
                w[i][j] = w[j][i] = Rand() % 1000 + 1;
                cnt ++;
            }
        }
    }
    for (int i, j; !cnt; cnt ++) {
        do {
            i = Rand() % N + 1;
            j = Rand() % N + 1;
        } while (i == j);
        w[i][j] = w[j][i] = Rand() % 1000 + 1;
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fprintf(f, "%d%c", w[i][j], j < N ? ' ' : '\n');;
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    for (int i = 2; i <= 10; i ++) gen_one(i);
}