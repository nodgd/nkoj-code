#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x250208c);
int sid, pid;
char fn[1000];

const int MAX_N = 3000 + 5;

void gen_one(int nb, int nw, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static char e[MAX_N][MAX_N];
    memset(e, 0, sizeof(e));

    if (Ty == "rand") {
        for (int i = 1; i <= nb; i ++) {
            for (int j = 1; j <= nw; j ++) {
                e[i][j] = Rand() % 2 + '0';
            }
        }
    } else {
        static int b[MAX_N], w[MAX_N];
        int sb = 0, sw = 0;
        for (int i = 1; i <= nb; i ++) {
            b[i] = Rand() % nw + 1;
            sb += b[i];
        }
        for (int i = 1; i <= nw; i ++) {
            w[i] = Rand() % nb + 1;
            sw += w[i];
        }
        for (int i; sb != sw; ) {
            if (Rand() % 2) {
                i = Rand() % nb + 1;
                if (sb < sw && b[i] < nw) b[i] ++, sb ++;
                if (sb > sw && b[i] > 1) b[i] --, sb --;
            } else {
                i = Rand() % nw + 1;
                if (sb < sw && w[i] > 1) w[i] --, sw --;
                if (sb > sw && w[i] < nb) w[i] ++, sw ++;
            }
        }
        for (int i = 1; i <= nb; i ++) {
            for (int j = 1; j <= nw; j ++) {
                e[i][j] = '0';
            }
        }
        if (Ty == "luck") {
            for (int x, y; sb; sb --) {
                do {
                    x = Rand() % nb + 1;
                } while (!b[x]);
                do {
                    y = Rand() % nw + 1;
                } while (!w[y]);
                e[x][y] = '1';
                b[x] --, w[y] --;
            }
        } else {
            static int x[MAX_N], y[MAX_N];
            for (int i = 1; i <= nb; i ++) x[i] = i;
            for (int j = 1; j <= nw; j ++) y[j] = j;
            sort(x + 1, x + 1 + nb, [] (int i, int j) {
                return x[i] > x[j];
            });
            sort(y + 1, y + 1 + nw, [] (int i, int j) {
                return y[i] > y[j];
            });
            for (int i = 1; i <= nb; i ++) {
                for (int j = 1, t = b[x[i]]; j <= nw; j ++) {
                    e[x[i]][y[j]] = j <= t ? '1' : '0';
                }
            }
        }
    }

    fprintf(f, "%d %d\n", nb, nw);
    for (int i = 1; i <= nb; i ++) {
        fprintf(f, "%s\n", e[i] + 1);
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(5, 5, "rand");
    gen_one(5, 5, "sort");
    gen_one(5, 5, "luck");

    sid = 2, pid = 0;
    gen_one(1, 3000, "rand");
    gen_one(1, 3000, "rand");

    sid = 3, pid = 0;
    gen_one(2, 3000, "rand");
    gen_one(3, 3000, "rand");
    gen_one(4, 3000, "rand");
    gen_one(4, 3000, "luck");
    gen_one(4, 3000, "sort");

    sid = 4, pid = 0;
    gen_one(300, 300, "rand");
    gen_one(300, 300, "luck");
    gen_one(300, 300, "sort");

    sid = 5, pid = 0;
    gen_one(3000, 3000, "rand");
    gen_one(3000, 3000, "luck");
    gen_one(3000, 3000, "sort");

    sid = 0, pid = 2;
    gen_one(1, 3000, "rand");
    gen_one(2, 3000, "rand");
    gen_one(300, 300, "sort");
    gen_one(3000, 3000, "luck");
    return 0;
}