#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12278);
int sid, pid;
char fn[1000];

void gen_one(int N, int Q = -1) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    int A = 1e9;
    if (Q == -1) Q = N;
    if (sid == 0) A = 5;

    fprintf(fin, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int a, b;
        do {
            a = Rand() % A + 1;
            b = Rand() % A + 1;
        } while (a >= b);
        fprintf(fin, "%d %d\n", a, b);
    }
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 2 + 1, a, b, c;
        if (sid == 4 || sid == 5) op = 2;
        if (op == 1) {
            c = Rand() % N + 1;
            do {
                a = Rand() % A + 1;
                b = Rand() % A + 1;
            } while (a >= b);
            fprintf(fin, "%d %d %d %d\n", op, c, a, b);
        } else {
            a = Rand() % N;
            b = Rand() % N;
            if (sid == 4) a = 0;
            if (a > b) swap(a, b);
            c = Rand() % (b - a + 1 << 1) + 1;
            fprintf(fin, "%d %d %d %d\n", op, a, b, c);
        }
    }
    fclose(fin);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 0, pid = 0;
    gen_one(5, 10);
    gen_one(15, 30);

    sid = 1, pid = 0;
    gen_one(15);

    sid = 2, pid = 0;
    gen_one(300);

    sid = 3, pid = 0;
    gen_one(2000);

    sid = 4, pid = 0;
    gen_one(1e5);

    sid = 5, pid = 0;
    gen_one(1e5);

    sid = 6, pid = 0;
    gen_one(8e4);

    sid = 7, pid = 0;
    gen_one(1e5);
}