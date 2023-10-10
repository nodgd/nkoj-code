#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x108cc);
int pid;
char fn[10000];

const int MAX_N = 100000 + 5;
const int MAX_Q = 500000 + 5;

void gen_one(int N, int Q, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int rx[MAX_N], ry[MAX_N], rw[MAX_N];
    static int bx[MAX_N], by[MAX_N], bw[MAX_N];
    static int ql[MAX_Q], qr[MAX_Q], qp[MAX_Q];
    int L = 1e9;
    set<int> sx, sy;

    for (int i = 1; i <= Q; i ++) {
        if (i <= max(1, Q / 1000)) {
            do {
                ql[i] = -L + Rand() % 1000;
            } while (sx.count(ql[i]));
            do {
                qr[i] = 1 + Rand() % 1000;
            } while (sx.count(qr[i]));
        } else if (i <= max(1, Q / 1000) * 2) {
            do {
                ql[i] = -1 - Rand() % 1000;
            } while (sx.count(ql[i]));
            do {
                qr[i] = L - Rand() % 1000;
            } while (sx.count(qr[i]));
        } else {
            do {
                ql[i] = -1 - Rand() % L;
            } while (sx.count(ql[i]));
            do {
                qr[i] = 1 + Rand() % L;
            } while (sx.count(qr[i]));
            int ty = Rand() % 50;
            if (ty >= 9 || Ty == 1) continue;
            if (ty % 3) {
                for (int j = 1, t; j <= 10; j ++) {
                    do {
                        t = -1 - Rand() % L;
                    } while (sx.count(t));
                    ql[i] = ty % 3 == 1 ? min(ql[i], t) : max(ql[i], t);
                }
            }
            if (ty / 3) {
                for (int j = 1, t; j <= 10; j ++) {
                    do {
                        t = 1 + Rand() % L;
                    } while (sx.count(t));
                    qr[i] = ty % 3 == 1 ? min(qr[i], t) : max(qr[i], t);
                }
            }
        }
        assert(!sx.count(ql[i]));
        assert(!sx.count(qr[i]));
        sx.insert(ql[i]);
        sx.insert(qr[i]);
    }
    for (int i = 1; i <= N; i ++) {
        do {
            rx[i] = -1 - Rand() % L;
        } while (sx.count(rx[i]));
        do {
            ry[i] = 1 + Rand() % L;
        } while (sy.count(ry[i]));
        sx.insert(rx[i]);
        sy.insert(ry[i]);
        rw[i] = Rand() % L + 1;
    }
    for (int i = 1; i <= N; i ++) {
        do {
            bx[i] = 1 + Rand() % L;
        } while (sx.count(bx[i]));
        do {
            by[i] = 1 + Rand() % L;
        } while (sy.count(by[i]));
        sx.insert(bx[i]);
        sy.insert(by[i]);
        bw[i] = Rand() % L + 1;
    }
    for (int i = 1; i * i <= N * 4; i ++) {
        int j = Rand() % N + 1;
        (i & 1 ? rw[i] : bw[i]) = L - Rand() % (L / 5);
    }
    for (int i = 1; i <= Q; i ++) qp[i] = i;
    if (Ty == 1) {
        sort(ql + 1, ql + Q + 1);
        sort(qr + 1, qr + Q + 1);
    } else {
        shuffle(qp + 1, qp + Q + 1, Rand);
    }


    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d %d\n", rx[i], ry[i], rw[i]);
        assert(-1e9 <= rx[i] && rx[i] <= -1);
        assert(1 <= ry[i] && ry[i] <= 1e9);
        assert(1 <= rw[i] && rw[i] <= 1e9);
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d %d\n", bx[i], by[i], bw[i]);
        assert(1 <= bx[i] && bx[i] <= 1e9);
        assert(1 <= by[i] && by[i] <= 1e9);
        assert(1 <= bw[i] && bw[i] <= 1e9);
    }
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int j = qp[i];
        fprintf(f, "%d %d\n", ql[j], qr[j]);
        assert(-1e9 <= ql[j] && ql[j] <= -1);
        assert(1 <= qr[j] && qr[j] <= 1e9);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100, 500);
    gen_one(500, 500000);
    gen_one(100000, 10);
    gen_one(100000, 500000, 1);
    gen_one(100000, 500000);

    pid = 102;
    gen_one(100000, 10, 1);
    gen_one(100000, 500000);
    return 0;
}