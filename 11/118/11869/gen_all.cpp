#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11869);
int sid, pid;
char fn[1000];

const int MAX_N = 200 + 5;

void gen_one(int N, int K) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N], b[MAX_N];
    int A = 1e6;
    if (pid % 3 == 0) {
        for (int i = 0; i < N; i ++) {
            a[i] = Rand() % A + 1;
            b[i] = Rand() % A + 1;
        }
    } else if (pid % 3 == 1) {
        int p = 0;
        for (int i = 0; i < N; i ++) {
            a[i] = Rand() % A + 1;
            b[i] = Rand() % A + 1;
            if (p == 0) {
                if (a[i] > b[i]) swap(a[i], b[i]);
            } else {
                if (a[i] < b[i]) swap(a[i], b[i]);
            }
            if (Rand() % 15 == 0) p ^= 1;
        }
    } else {
        for (int i = 0; i < N; i ++) {
            a[i] = Rand() % A + 1;
            b[i] = Rand() % A + 1;
        }
        for (int i = 1; i < 20; i ++) {
            int l = Rand() % N;
            int r = Rand() % N;
            int p = Rand() % 2;
            int t = Rand() % 10 + 2;
            if (l > r) swap(l, r);
            for (int j = l; j <= r; j ++) {
                int &x = (p ? a : b)[j];
                x = (x + t - 1) / t;
            }
        }
    }

    fprintf(f, "%d %d\n", N, K);
    for (int i = 0; i < N; i ++) {
        fprintf(f, "%d%c", a[i], i + 1 < N ? ' ' : '\n');
    }
    for (int i = 0; i < N; i ++) {
        fprintf(f, "%d%c", b[i], i + 1 < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(10, 1);
    gen_one(10, 1);
    gen_one(10, 1);

    sid = 2, pid = 0;
    gen_one(200, 1);
    gen_one(200, 1);
    gen_one(200, 1);

    sid = 3, pid = 0;
    gen_one(200, 2);
    gen_one(200, 2);
    gen_one(200, 2);

    sid = 4, pid = 0;
    gen_one(200, 3);
    gen_one(200, 3);
    gen_one(200, 3);

    sid = 5, pid = 0;
    gen_one(200, 10);
    gen_one(200, 10);
    gen_one(200, 10);
    gen_one(200, 40);
    gen_one(200, 50);
    gen_one(200, 60);
    gen_one(200, 80);
    gen_one(200, 100);
    gen_one(200, 120);
    gen_one(200, 190);
    gen_one(200, 195);
    gen_one(200, 200);
    gen_one(200, 201);
    return 0l;
}