#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10435);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, L, R, a[MAX_N];

void gen_one(int N_, int L_, int len, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, L = L_;
    R = L + len - 1;
    for (int i = 1; i <= N; i ++) a[i] = i;
    shuffle(a + 1, a + 1 + N, Rand);
    if (Ty == 1) {
        sort(a + R + 1, a + N + 1);
        for (int i = 1; i < L; i ++) {
            int k1 = i, k2 = i;
            for (int j = i; j < L; j ++) {
                if (a[j] < a[k1]) k1 = j;
                if (a[j] > a[k2]) k2 = j;
            }
            if (Rand() & 1) swap(k1, k2);
            swap(a[i], a[k1]);
        }
    } else if (Ty == 2) {
        sort(a + 1, a + N + 1);
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fprintf(f, "%d %d\n", L, R);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_high(int N_, int L_, int len) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, L = L_;
    R = L + len - 1;
    for (int i = 1; i <= N; i ++) a[i] = i;
    shuffle(a + 1, a + 1 + N, Rand);
    sort(a + R + 1, a + N + 1);
    for (int i = 1; i < L; i ++) {
        int k1 = i, k2 = i;
        for (int j = i; j < L; j ++) {
            if (a[j] < a[k1]) k1 = j;
            if (a[j] > a[k2]) k2 = j;
        }
        if (Rand() & 1) swap(k1, k2);
        swap(a[i], a[k1]);
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fprintf(f, "%d %d\n", L, R);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(200, 1, 200);
    gen_one(1e5, 1, 200);
    gen_one(1e5, 3, 200);
    gen_one(1e5, 6, 200);
    gen_one(1e5, 9, 200);
    gen_one(1e5, 11, 200);
    gen_one(1e5, 51, 200);
    gen_one(1e5, 101, 200);
    gen_one(1e5, 2333, 200);
    gen_one(1e5, 33333, 200);

    gen_one(200, 1, 2000);
    gen_one(1e5, 1, 2000);
    gen_one(1e5, 3, 2000);
    gen_one(1e5, 6, 2000);
    gen_one(1e5, 9, 2000);
    gen_one(1e5, 11, 2000);
    gen_one(1e5, 51, 2000);
    gen_one(1e5, 101, 2000);
    gen_one(1e5, 2333, 2000);
    gen_one(1e5, 33333, 2000);

    gen_one(1e5, 1, 2000, 1);
    gen_one(1e5, 5, 2000, 1);
    gen_one(1e5, 10, 2000, 1);
    gen_one(1e5, 20, 2000, 1);
    gen_one(1e5, 6666, 1, 2);
    gen_one(1e5, 9999, 2, 2);
    gen_one(1e5, 23333, 10, 2);
    return 0;
}