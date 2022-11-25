#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x100c);
int sid, pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

int N, Q;
int a[MAX_N], diff;

void gen_one(int N_, int Q_, int ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_;
    fprintf(f, "%d %d\n", N, Q);
    auto rnd = [&] () {
        int x = Rand() % N + 1;
        if (ty % 10 == 1) {
            for (; x > 1 && (Rand() & 1); x >>= 1);
        } else if (ty % 10 == 2) {
            x = N / 4 + Rand() % (N / 4);
        }
        return x;
    };

    for (int i = 1; i <= N; i ++) {
        a[i] = rnd();
        fprintf(f, "%d%c", a[i], i + 1 < N ? ' ' : '\n');
    }
    diff = 0;
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 2 + 1, x, y;
        if (ty / 10 == 3) op = 2;
        if (op == 1) {
            if (!diff) {
                diff = x = Rand() % N + 1;
                y = rnd();
            } else {
                x = diff, y = a[x];
            }
        } else {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            if (x > y) swap(x, y);
            if (ty / 10 == 2) x = 1, y = N;
        }
        fprintf(f, "%d %d %d\n", op, x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    gen_one(500, 500, 0);
    gen_one(500, 500, 1);
    gen_one(500, 500, 2);

    sid = 2, pid = 0;
    gen_one(5000, 5000, 0);
    gen_one(5000, 5000, 1);
    gen_one(5000, 5000, 2);

    sid = 3, pid = 0;
    gen_one(200000, 200000, 10);
    gen_one(200000, 200000, 11);
    gen_one(200000, 200000, 12);
    
    sid = 4, pid = 0;
    gen_one(200000, 200000, 20);
    gen_one(200000, 200000, 21);
    gen_one(200000, 200000, 22);

    sid = 5, pid = 0;
    gen_one(200000, 200000, 30);
    gen_one(200000, 200000, 31);
    gen_one(200000, 200000, 32);

    sid = 6, pid = 0;
    gen_one(200000, 200000, 0);
    gen_one(200000, 200000, 1);
    gen_one(200000, 200000, 2);

    sid = 7, pid = 0;
    gen_one(1000000, 1000000, 0);
    gen_one(1000000, 1000000, 1);
    gen_one(1000000, 1000000, 2);

    return 0;
}