#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int pid;
char fn[1000];

const int MAX_N = 80000 + 5;

int N, M;
int a[MAX_N];

int main() {
    Rand.seed(time(0));
    pid = Rand() >> 1;
    sprintf(fn, "data/%d.in", pid);
    FILE *f = fopen(fn, "w");

    N = 80000;
    M = 80000;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        if (i & 1) {
            a[i] = 1 + Rand() % (N / 10);
        } else {
            a[i] = N - Rand() % (N / 10);
        }
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op, l, r, x;
        if (i <= M * 0.9) {
            op = Rand() % 100 == 0 ? 2 : 1;
            if (op == 1) {
                do {
                    l = Rand() % N + 1;
                    r = l + Rand() % (N / 10);
                } while (r > N);
            } else {
                l = 1 + Rand() % (N / 10);
                r = N / 2 - Rand() % (N / 10);
                if (Rand() & 1) {
                    l += N / 2;
                    r += N / 2;
                }
            }
        } else {
            op = Rand() % 2 + 1;
            do {
                l = Rand() % N + 1;
                r = l + N * 0.6 + Rand() % (N / 10);
            } while (r > N);
        }
        if (op == 1) {
            int xl = max(N - i * 1.5, (M + 1 - i) * 0.5);
            int xr = min(N - i * 0.5, (M + 1 - i) * 1.5);
            xl = min(max(xl, 1), N);
            xr = min(max(xr, 1), N);
            if (xl > xr) swap(xl, xr);
            x = xl + Rand() % (xr - xl + 1);
        } else {
            x = Rand() % (r - l + 1) + 1;
        }
        fprintf(f, "%d %d %d %d\n", op, l, r, x);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
    return 0;
}
