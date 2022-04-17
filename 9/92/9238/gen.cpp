#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9238);
int sid, pid;
char fn[100];

const int MAX_N = 100000 + 5;
int N, M, Q, A;
int a[MAX_N], ql[MAX_N], qr[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    set<pair<int,int>> q;
    for (int i = 1; i <= Q; i ++) {
        while (1) {
            ql[i] = Rand() % N + 1;
            qr[i] = Rand() % N + 1;
            if (ql[i] > qr[i]) swap(ql[i], qr[i]);
            if (i > 1ll * N * (N + 1) >> 1) break;
            if (!q.count(make_pair(ql[i], qr[i]))) break;
        }
        q.insert(make_pair(ql[i], qr[i]));
        fprintf(f, "%d %d\n", ql[i], qr[i]);
    }
    fclose(f);
}

void gen1() {
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (A + 1);
    }
    gen_write();
}
void gen2() {
    int B = sqrt(A);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (B + 1);
    }
    for (int i = 1; i <= N; i += Rand() % 4 + 1) {
        a[i] = Rand() % (A + 1);
    }
    gen_write();
}


int main() {
    if (1) {
        sid = 1, pid = 0;
        N = M = Q = 1;
        gen1();
        M = 1;
        N = Q = 10, A = 1e9;
        gen1();
        N = Q = 300;
        gen1(), gen2();
        N = 1e5 - 10, Q = 1e5;
        gen1(), gen2();
        N = 1e5, Q = 1e5 - 5;
        gen1(), gen2();
    }
    if (2) {
        sid = 2, pid = 0;
        N = M = Q = 1;
        gen1();
        N = Q = 10, A = 1e9, M = N;
        gen1();
        N = Q = 300, M = N;
        gen1(), gen2();
        N = 1e5 - 10, Q = 1e5, M = N;
        gen1(), gen2();
        N = 1e5, Q = 1e5 - 5, M = N;
        gen1(), gen2();
    }
    if (3) {
        sid = 3, pid = 0;
        N = M = Q = 1;
        gen1();
        N = Q = 300;
        M = 1;
        gen1(), gen2();
        M = 5;
        gen1(), gen2();
        M = 30;
        gen1(), gen2();
        M = 100;
        gen1(), gen2();
        M = 287;
        gen1(), gen2();
        M = 300;
        gen1(), gen2();
    }

    if (4) {
        sid = 4, pid = 0;
        N = Q = 5000;
        M = 1;
        gen1(), gen2();
        M = 4;
        gen1(), gen2();
        M = 70;
        gen1(), gen2();
        M = 233;
        gen1(), gen2();
        M = 4399;
        gen1(), gen2();
        M = 5000;
        gen1(), gen2();
    }

    if (5) {
        sid = 5, pid = 0;
        N = Q = 100000;
        M = 2;
        gen1(), gen2();
        M = 3;
        gen1(), gen2();
        M = 5;
        gen1(), gen2();
    }

    if (6) {
        sid = 6, pid = 0;
        N = Q = 100000;
        M = 10;
        gen1(), gen2();
        M = 25;
        gen1(), gen2();
        M = 100;
        gen1(), gen2();
    }

    if (7) {
        sid = 7, pid = 0;
        N = Q = 50000;
        M = 1;
        gen1(), gen2();
        M = 7;
        gen1(), gen2();
        M = 70;
        gen1(), gen2();
        M = 666;
        gen1(), gen2();
        M = 1233;
        gen1(), gen2();
        M = 43299;
        gen1(), gen2();
        M = 50000;
        gen1(), gen2();
    }

    if (8) {
        sid = 8, pid = 0;
        N = Q = 100000;
        M = 123;
        gen1(), gen2();
        M = 1123;
        gen1(), gen2();
        M = 11123;
        gen1(), gen2();
        M = 43299;
        gen1(), gen2();
        M = 67890;
        gen1(), gen2();
    }
    return 0;
}