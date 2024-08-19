#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x111b);
int pid;
char fn[1000];

const int MAX_N = 1000 + 5;

int a[MAX_N], b[MAX_N];

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int A = 1000;
    if (Ty == "01") {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % 2;
            b[i] = Rand() % 2;
        }
    } else if (Ty == "rand") {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A * 2 + 1) - A;
            b[i] = Rand() % (A * 2 + 1) - A;
        }
    } else if (pid % 3 == 0) {
        int a0, d;
        do {
            a0 = Rand() % (A * 2 + 1) - A;
            d = Rand() % (A * 2 + 1) - A;
        } while (abs(a0 + N * d) > A);
        for (int i = 1; i <= N; i ++) {
            a[i] = a0 + i * d;
            assert(-A <= a[i] && a[i] <= A);
            b[i] = a[i];
            if (Rand() % 10) b[i] = Rand() % (A * 2 + 1) - A;
            if (Rand() & 1) swap(a[i], b[i]);
        }
    } else {
        int k = Rand() % 25 + 15;
        int a0, d;
        do {
            a0 = Rand() % (A * 2 + 1) - A;
            d = Rand() % (A * 2 + 1) - A;
        } while (abs(a0 + N * d) > A);
        for (int i = 1; i <= N; i ++) {
            a[i] = a0 + i * d;
            if (Rand() % 100 <= k) a[i] = Rand() % (A * 2 + 1) - A;
        }
        do {
            a0 = Rand() % (A * 2 + 1) - A;
            d = Rand() % (A * 2 + 1) - A;
        } while (abs(a0 + N * d) > A);
        for (int i = 1; i <= N; i ++) {
            b[i] = a0 + i * d;
            if (Rand() % 100 <= k) b[i] = Rand() % (A * 2 + 1) - A;
        }
    }
    
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}



int main() {
    gen_one(5, "01");
    gen_one(3);
    gen_one(60);
    gen_one(60);
    gen_one(60);

    gen_one(100);
    gen_one(100);
    gen_one(100);
    gen_one(300);
    gen_one(300);
    gen_one(300);
    gen_one(300);

    gen_one(1000, "rand");
    gen_one(1000, "01");

    gen_one(1000);
    gen_one(1000);
    gen_one(1000);
    gen_one(1000);
    gen_one(1000);
    gen_one(1000);
    return 0;
}