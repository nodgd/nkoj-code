#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
int N, M;
int a[MAX_N], b[MAX_N];
int P1, P2;

void gen_write() {
    static char fn[100];
    sprintf(fn, "data/data%d-%02d.in", P1, ++ P2);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fprintf(f, "%d\n", M);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", b[i], i < M ? ' ' : '\n');
    }
    fclose(f);
}
void gen1(int N_, int M_, int A, int B, int ty) {
    N = N_, M = M_, A = min(3, A);
    for (int i = 1; i <= N; i ++) {
        if (ty == 0) {
            a[i] = (rand() << 15 | rand()) % A + 1;
        } else {
            if ((rand() << 15 | rand()) % ty == 0) {
                if ((rand() << 15 | rand()) % ty == 0) {
                    a[i] = 3;
                } else a[i] = 2;
            } else a[i] = 1;
        }
        a[i] = max(1, min(a[i], A));
    }
    for (int i = 1; i <= M; i ++) {
        if (P2 & 1) b[i] = (rand() << 15 | rand()) % B + 1;
        else b[i] = B - rand();
        b[i] = max(1, min(b[i], B));
    }
    gen_write();
}

int main() {
    if (1) {
        P1 ++, P2 = 0;
        gen1(1e5, 1e5 - 100, 1, 1e9, 0);
        gen1(1e5 - 100, 1e5, 1, 1e9, 0);
    }
    if (2) {
        P1 ++, P2 = 0;
        gen1(1e5 - 100, 1e5, 3, 2, 0);
        gen1(1e5, 1e5 - 100, 3, 2, 0);
        gen1(1e5 - 100, 1e5, 3, 2, 1);
        gen1(1e5, 1e5 - 100, 3, 2, 1);
        gen1(1e5 - 100, 1e5, 3, 2, 4);
        gen1(1e5, 1e5 - 100, 3, 2, 4);
    }
    if (3) {
        P1 ++, P2 = 0;
        gen1(1e5 - 100, 1e5, 2, 1e9, 0);
        gen1(1e5, 1e5 - 100, 2, 1e9, 0);
        gen1(1e5 - 100, 1e5, 2, 1e9, 1);
        gen1(1e5, 1e5 - 100, 2, 1e9, 1);
        gen1(1e5 - 100, 1e5, 2, 1e9, 4);
        gen1(1e5, 1e5 - 100, 2, 1e9, 4);
    }
    if (4) {
        P1 ++, P2 = 0;
        gen1(1e5 - 100, 1e5, 3, 3, 0);
        gen1(1e5, 1e5 - 100, 3, 3, 0);
        gen1(1e5 - 100, 1e5, 3, 3, 1);
        gen1(1e5, 1e5 - 100, 3, 3, 1);
        gen1(1e5 - 100, 1e5, 3, 3, 4);
        gen1(1e5, 1e5 - 100, 3, 3, 4);
    }
    if (5) {
        P1 ++, P2 = 0;
        gen1(1e5 - 100, 1e5, 3, 4, 0);
        gen1(1e5, 1e5 - 100, 3, 4, 0);
        gen1(1e5 - 100, 1e5, 3, 4, 1);
        gen1(1e5, 1e5 - 100, 3, 4, 1);
        gen1(1e5 - 100, 1e5, 3, 4, 4);
        gen1(1e5, 1e5 - 100, 3, 4, 4);
    }
    if (6) {
        P1 ++, P2 = 0;
        gen1(200, 180, 3, 1e9, 0);
        gen1(180, 200, 3, 1e9, 0);
        gen1(200, 180, 3, 1e9, 1);
        gen1(180, 200, 3, 1e9, 1);
        gen1(200, 180, 3, 1e9, 4);
        gen1(180, 200, 3, 1e9, 4);
    }
    if (7) {
        P1 ++, P2 = 0;
        gen1(1e5 - 100, 1e5, 3, 1e9, 0);
        gen1(1e5, 1e5 - 100, 3, 1e9, 0);
        gen1(1e5 - 100, 1e5, 3, 1e9, 1);
        gen1(1e5, 1e5 - 100, 3, 1e9, 1);
        gen1(1e5 - 100, 1e5, 3, 1e9, 4);
        gen1(1e5, 1e5 - 100, 3, 1e9, 4);
        gen1(1e5, 1e5, 3, 1e9, 256);
        gen1(1e5, 1e5, 3, 1e9, 16);
    }
    return 0;
}