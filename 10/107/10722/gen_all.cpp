#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf186400 + 'g');
int pid;
char fn[1000];

const int MAX_T = 20000 + 5;
const int MAX_N = 500 + 5;
const int MAX_N2 = 250000 + 5;

int N, a[MAX_N][MAX_N], b[MAX_N][MAX_N];
int v[MAX_N2], dr[MAX_N], dc[MAX_N];

void gen_one(string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int N_[MAX_T];
    int T = 1;
    if (Ty != "small") {
        N_[1] = 500;
    } else {
        T = 20000;
        int SN = T * 9, SN_ = 250000;
        for (int i = 1; i <= T; i ++) N_[i] = 3;
        for (int i; SN - 9 + 16 <= SN_; ) {
            do {
                i = Rand() % T + 1;
            } while (SN + N_[i] * 2 + 1 > SN_);
            SN += N_[i] * 2 + 1;
            N_[i] ++;
        }
    }

    auto rotate_row = [&] () {
        for (int i = 1; i <= N; i ++) {
            if (!dr[i]) continue;
            for (int j = 1; j <= N; j ++) {
                v[j] = b[i][j - dr[i] >= 1 ? j - dr[i] : j - dr[i] + N];
            }
            for (int j = 1; j <= N; j ++) {
                b[i][j] = v[j];
            }
        }
    };
    auto rotate_col = [&] () {
        for (int j = 1; j <= N; j ++) {
            if (!dc[j]) continue;
            for (int i = 1; i <= N; i ++) {
                v[i] = b[i - dc[j] >= 1 ? i - dc[j] : i - dc[j] + N][j];
            }
            for (int i = 1; i <= N; i ++) {
                b[i][j] = v[i];
            }
        }
    };

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = N_[tid];
        int ty = Rand() % 100;
        if (Ty == "row") ty = 0;
        if (Ty == "col") ty = 10;
        if (Ty == "both") ty = 20;
        if (Ty == "same") ty = 98;
        if (Ty == "rand") ty = 99;

        for (int i = 1; i <= N * N; i ++) v[i] = i;
        shuffle(v + 1, v + 1 + N * N, Rand);
        for (int i = 1; i <= N; i ++) {
            dr[i] = dc[i] = 0;
            for (int j = 1; j <= N; j ++) {
                a[i][j] = v[(i - 1) * N + j];
                b[i][j] = a[i][j];
            }
        }

        if (ty >= 99) {
            shuffle(v + 1, v + 1 + N * N, Rand);
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= N; j ++) {
                    b[i][j] = v[(i - 1) * N + j];
                }
            }
        } else if (ty >= 98) {
            ;
        } else if (ty < 10) {
            for (int i = 1; i <= N; i ++) {
                dr[i] = Rand() % N;
            }
            rotate_row();
        } else if (ty < 20) {
            for (int j = 1; j <= N; j ++) {
                dc[j] = Rand() % N;
            }
            rotate_col();
        } else {
            int p = Rand(), q = Rand();
            for (int i = 1; i <= N; i ++) {
                if (Rand() > p) continue;
                dc[i] = Rand() % (N - 1) + 1;
                if (v[dc[i]] == -1) dc[i] = 0;
                v[dc[i]] = -1;
            }
            for (int i = 1; i <= N; i ++) {
                if (Rand() > q) continue;
                dr[i] = Rand() % (N - 1) + 1;
                if (v[dr[i]] == -2) dr[i] = 0;
                v[dr[i]] = -2;
            }
            shuffle(dc + 1, dc + 1 + N, Rand);
            shuffle(dr + 1, dr + 1 + N, Rand);

            if (Rand() & 1) {
                rotate_row(), rotate_col();
            } else {
                rotate_col(), rotate_row();
            }
        }
        fprintf(f, "%d\n", N);
        // fprintf(f, "ty=%d\n", ty);
        // for (int i = 1; i <= N; i ++) {
        //     fprintf(f, "i=%d, dr=%d, dc=%d\n", i, dr[i], dc[i]);
        // }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                fprintf(f, "%d%c", a[i][j], j < N ? ' ' : '\n');
            }
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                fprintf(f, "%d%c", b[i][j], j < N ? ' ' : '\n');
            }
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one("small");
    gen_one("row");
    gen_one("row");
    gen_one("col");
    gen_one("col");
    gen_one("both");
    gen_one("both");
    gen_one("both");
    gen_one("rand");
    gen_one("same");
    return 0;
}