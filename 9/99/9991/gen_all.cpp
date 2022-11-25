#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x99d);
int sid, pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 100000 + 5;

void gen(int N, int Q, i64 X) {
    if (pid % 2 && N > 100 && Q > 100) {
        (Rand() & 1 ? N : Q) -= Rand() % 10;
    }

    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 3 + 1;
        i64 x, y;
        if (op == 1 || op == 2) {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (N > 1 && x == y);
        } else {
            x = Rand() % X + 1;
            y = Rand() % X + 1;
        }
        fprintf(f, "%d %lld %lld\n", op, x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen(10, 10, 10);
    gen(200, 200, 200);
    gen(1, 5000, 1);
    gen(2, 5000, 2);
    gen(5000, 5000, 5000);
    gen(5000, 5000, 5000);

    sid = 2, pid = 0;
    gen(5000, 5000, 1e6);
    gen(5000, 5000, 1e9);
    gen(5000, 5000, 1e18);
    gen(5000, 5000, 1e18);

    sid = 3, pid = 0;
    gen(1, 1e5, 1);
    gen(2, 1e5, 2);
    gen(1e5, 1e5, 1e5);
    gen(1e5, 1e5, 1e5);

    sid = 4, pid = 0;
    gen(1, 1e5, 1e18);
    gen(2, 1e5, 1e18);
    gen(1e5, 1e5, 1e6);
    gen(1e5, 1e5, 1e9);
    gen(1e5, 1e5, 1e18);
    gen(1e5, 1e5, 1e18);

    return 0;
}