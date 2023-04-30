#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10430);
int pid;
char fn[10000];

const int MAX_N = 6000 + 5;

int N;
char a[MAX_N];
int b[MAX_N];

void gen_extra(int N_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    while (1) {
        int c0 = 0, c1 = 0;
        for (int i = 1; i <= N; i ++) {
            if (Ty % 10 == 1) {
                a[i] = Rand() & 1 ? '(' : ')';
            } else if (Ty % 10 == 2) {
                a[i] = i & 1 ? '(' : ')';
            } else if (Ty % 10 == 3) {
                a[i] = i <= N / 2 ? ')' : '(';
            }
            if (Ty / 10 == 1) {
                b[i] = i % 3;
            } else if (Ty / 10 == 2) {
                b[i] = Rand() % 3;
            } else if (Ty / 10 == 3) {
                b[i] = Rand() % 2;
                if (Rand() % 200 == 0) b[i] = 2;
            } else if (Ty / 10 == 4) {
                b[i] = Rand() % 2;
                if (Rand() % 200 != 0) b[i] = 2;
            }
            c0 += b[i] != 1;
            c1 += b[i] != 0;
        }
        if ((~c0 & 1) && (~c1 & 1)) {
            break;
        }
    }

    fprintf(f, "%d\n", N);
    a[N + 1] = 0;
    fprintf(f, "%s\n", a + 1);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_extra(6000, 11);
    gen_extra(6000, 12);
    gen_extra(6000, 13);
    gen_extra(6000, 21);
    gen_extra(6000, 22);
    gen_extra(6000, 23);
    gen_extra(6000, 33);
    gen_extra(6000, 43);
    return 0;
}