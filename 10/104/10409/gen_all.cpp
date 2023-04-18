#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(10409);
int sid, pid;
char fn[1000];

const int MAX_N = 20 + 5;
const int MAX_2N = 1 << 20 | 5;

int N;
int a[MAX_2N];

void gen_one(int N_, int Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    int sa = 1e8;
    for (int i = 0; i < 1 << N; i ++) a[i] = 0;
    if (Ty == 1) {
        for (int i = 0; i < sa; i ++) {
            int j = Rand() % (1 << N);
            a[j] ++;
        }
    } else if (Ty == 2) {
        for (int i = 0; i < sa; i ++) {
            int j = Rand() % (1 << N * 2);
            j = sqrt(j);
            assert(0 <= j && j < 1 << N);
            a[j] ++;
        }
        shuffle(a, a + (1 << N), Rand);
    } else {
        int x = Rand() % N;
        for (int i = 0, j; i < sa; i ++) {
            while (1) {
                j = Rand() % (1 << N);
                if (j == (1 << N) - 1) break;
                if (~j >> x & 1) break;
            }
            a[j] ++;
        }
    }
    fprintf(f, "%d\n", N);
    for (int i = 0; i < 1 << N; i ++) {
        double b = a[i] * 1e-8;
        fprintf(f, "%.8lf%c", b, i + 1 < 1 << N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_small(int N) {
    assert(N <= 2);
    for (int s = 1; s < 1 << (1 << N); s ++) {
        sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
        FILE *f = fopen(fn, "w");

        for (int i = 0; i < 1 << N; i ++) a[i] = 0;
        int sa = 1e8;
        for (int i = 0, j; i < sa; i ++) {
            do {
                j = Rand() % (1 << N);
            } while ((~s >> j & 1) && Rand() % 233);
            a[j] ++;
        }

        fprintf(f, "%d\n", N);
        for (int i = 0; i < 1 << N; i ++) {
            double b = a[i] * 1e-8;
            fprintf(f, "%.8lf%c", b, i + 1 < 1 << N ? ' ' : '\n');
        }
        fclose(f);
        sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
        system(fn);
    }
}

int main() {
    sid = 1, pid = 0;
    gen_one(1, 1);
    gen_one(1, 2);
    gen_one(1, 3);
    gen_one(2, 1);
    gen_one(2, 2);
    gen_one(2, 3);
    gen_small(1);
    gen_small(2);

    sid = 2, pid = 0;
    gen_one(7, 1);
    gen_one(7, 2);
    gen_one(7, 3);
    
    sid = 3, pid = 0;
    gen_one(10, 1);
    gen_one(10, 2);
    gen_one(10, 3);
    
    sid = 4, pid = 0;
    gen_one(15, 1);
    gen_one(15, 2);
    gen_one(15, 3);

    sid = 5, pid = 0;
    gen_one(20, 1);
    gen_one(20, 2);
    gen_one(20, 3);

    return 0;
}