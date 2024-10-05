#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11649);
int pid;
char fn[1000];

const int MAX_N = 1000 + 5;

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static long long a[MAX_N]; 

    a[1] = 0;
    for (int i = 2; i <= N; i ++) {
        if (Ty == 1 || Ty == 4) {
            a[i] = a[i - 1] + 1 + Rand() % 2;
        } else if (Ty == 2 || Ty == 5) {
            a[i] = a[i - 1] + 1 + Rand() % 100;
        } else if (Ty == 3) {
            a[i] = a[i - 1] + (1 + Rand() % 100) * (2 << Rand() % 5);
        }
    }
    if (Ty == 4 || Ty == 5)  {
        for (int i = 2; i <= N; i ++) {
            long long t = 0;
            for (int j = 1; j < 60; j ++) {
                t = t << 1 | a[i] & 1;
                a[i] >>= 1;
            }
            a[i] = t;
        }
        sort(a + 1, a + 1 + N);
    }
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%lld%c", a[i], i < N ? ' ' : '\n');
        // fprintf(f, "%016llx\n", a[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e3, 1);
    gen_one(1e3, 2);
    gen_one(1e3, 3);
    gen_one(1e3, 4);
    gen_one(1e3, 5);
}