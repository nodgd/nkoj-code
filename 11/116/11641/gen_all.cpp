#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11641);
int pid;
char fn[1000];

const int MAX_N = 100 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N], c[MAX_N];
    if (pid <= 8) {
        for (int i = 1; i <= N; i ++) {
            a[i] = -1;
            c[i] = 0;
        }
        for (int i = Rand() % min(N - 1, 5) + 1; i >= 1; i --) {
            int j;
            do {
                j = Rand() % N + 1;
            } while (a[j] != -1);
            a[j] = Rand() % (N - 1) + 1;
        }
        for (int i = 1; i <= N; i ++) {
            if (a[i] != -1) {
                c[a[i]] ++;
            }
        }
    } else if (pid == 9) {
        for (int i = N; i >= 1; i --) {
            a[i] = -1;
        }
        for (int i = 5; i >= 1; i --) {
            int j;
            do {
                j = Rand() % (N - 1) + 1;
            } while (a[j] != -1);
            a[j] = Rand() % (N - 1) + 1;
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            a[i] = max(i - 1, 2);
        }
        for (int i = 40; i >= 1; i --) {
            int j;
            do {
                j = Rand() % (N - 1) + 1;
            } while (a[j] == -1);
            a[j] = -1;
        }
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2);
    gen_one(3);
    gen_one(4);
    gen_one(5);
    gen_one(10);

    gen_one(30);
    gen_one(50);
    gen_one(100);
    gen_one(100);
    gen_one(100);
}