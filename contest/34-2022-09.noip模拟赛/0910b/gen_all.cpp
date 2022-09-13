#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x0910b);
int pid;
char fn[100];

const int MAX_N = 100000 + 5;

int N, M, S;
int a[MAX_N];


void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    if (pid & 1) {
        M = 2048, S = N * 2;
    } else {
        M = 64, S = 1919810;
    }
    int ty = (pid - 1) / 2 % 5;
    if (ty == 0 || ty == 2) N --;
    fprintf(stderr, "pid=%d    N=%d, M=%d, S=%d\n", pid, N, M, S);

    if (ty <= 1) {
        int n = N - (~N & 1);
        for (int i = 0; i < n; i ++) {
            a[i] = i * 2 % n;
        }
        if (n < N) {
            a[N - 1] = N - 1;
            if (Rand() & 1) {
                swap(a[0], a[N - 1]);
            }
        }
        n = Rand() % N;
        for (int i = 0; i < N; i ++) {
            a[i] = (a[i] + n) % N;
        }
    } else {
        for (int i = 0; i < N; i ++) {
            a[i] = i;
        }
        shuffle(a, a + N, Rand);
    }

    static int vis[MAX_N];
    fprintf(f, "%d %d %d\n", N, M, S);
    for (int i = 0; i < N; i ++) {
        assert(0 <= a[i] && a[i] < N);
        assert(vis[a[i]] != pid);
        vis[a[i]] = pid;
        fprintf(f, "%d%c", a[i], i + 1 < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}

int main() {
    for (int n = 10; n <= 100000; n *= 10) {
        for (int k = 1; k <= 10; k ++) {
            gen_one(n);
        }
    }
    return 0;
}