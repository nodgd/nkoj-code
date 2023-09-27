#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf186400 + 'i');
int pid;
char fn[1000];

const int MAX_N = 1000 + 5;

int N, Q, vis[MAX_N][MAX_N];

void gen_one(string Ty) {
    sprintf(fn, "data/tmp%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int N_[100 + 5];
    int T = 1;
    if (Ty == "big") {
        N_[1] = 1000;
    } else {
        T = 100;
        for (int i = 1; i <= T; i ++) N_[i] = 1;
        for (int SN = 100; ; ) {
            int i = 0;
            for (int j = 1; j <= 10000; j ++) {
                i = Rand() % T + 1;
                if (SN + N_[i] * 2 + 1 <= 1e6) break;
            }
            if (SN + N_[i] * 2 + 1 > 1e6) break;
            SN += N_[i] * 2 + 1;
            N_[i] ++;
        }
    }

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = N_[tid];
        Q = N * N;
        if (Ty == "small" && Q >= 100 && Rand() % 10 == 0) {
            Q -= Rand() % (Q / 10);
        }
        fprintf(f, "%d %d\n", N, Q);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                vis[i][j] = 0;
            }
        }
        for (int i = 1; i <= Q; i ++) {
            int x, y;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (vis[x][y]);
            vis[x][y] = 1;
            fprintf(f, "%d %d\n", x, y);
        }
    }
    fclose(f);
    sprintf(fn, "std_trans.exe %d", pid);
    system(fn);
}

int main() {
    gen_one("small");
    gen_one("big");
}