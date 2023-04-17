#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x0415c);
// mt19937 Rand(0x0415c);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int a[MAX_N], bl[MAX_N], br[MAX_N], bc[MAX_N], p[MAX_N];

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int A = 1e9;
    for (int i = 1; i <= N; i ++) {
        if (i <= N * 0.25) {
            a[i] = Rand() % (A + 1);
        } else if (i <= N * 0.50) {
            a[i] = Rand() % (A / 100 + 1);
        } else if (i <= N * 0.75) {
            do {
                a[i] = 0;
                for (int j = 0; j < 30; j ++) {
                    a[i] = a[i] << 1 | Rand() & 1;
                }
            } while (a[i] > A);
        } else {
            a[i] = A - Rand() % (A / 100);
        }
    }
    for (int i = 1; i <= M; i ++) {
        if (i <= M * 0.25) {
            int L = 1, R = N / 3;
            bl[i] = Rand() % (R - L + 1) + L;
            br[i] = Rand() % (R - L + 1) + L;
            if (bl[i] > br[i]) swap(bl[i], br[i]);
            bc[i] = Rand() % (A + 1);
        } else if (i <= M * 0.50) {
            int L = N / 3 + 1, R = N * 2 / 3;
            bl[i] = Rand() % (R - L + 1) + L;
            br[i] = Rand() % (R - L + 1) + L;
            if (bl[i] > br[i]) swap(bl[i], br[i]);
            do {
                bc[i] = 0;
                for (int j = 0; j < 30; j ++) {
                    bc[i] = bc[i] << 1 | Rand() & 1;
                }
            } while (bc[i] > A);
        } else if (i <= M * 0.75) {
            int L = N * 2 / 3 + 1, R = N;
            do {
                bl[i] = Rand() % (R - L + 1) + L;
                br[i] = bl[i] + Rand() % (N / 30);
            } while (br[i] > N);
            bc[i] = A - Rand() % (A / 20);
        } else {
            bl[i] = 1 + Rand() % (N / 10);
            br[i] = N - Rand() % (N / 10);
            bc[i] = Rand() % (A / 20 + 1);
        }
    }

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + M, Rand);
    for (int i = 1; i <= M; i ++) {
        int j = p[i];
        fprintf(f, "%d %d %d\n", bl[j], br[j], bc[j]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e3, 2e3);
    gen_one(1e5, 1e5);
    return 0;
}