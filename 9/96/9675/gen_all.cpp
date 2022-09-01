#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x9675);
int pid;
char fn[100];

const int MAX_N = 500000 + 5;
const int P = 998244353;

int N;
int a[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}
void gen1(int N_, int V = 0) {
    if (!V) V = P;
    N = N_;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % V;
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= 50; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
        } while (r - l < N / 10);
        reverse(a + l, a + r + 1);
    }
    for (int i = 1; 1 << i <= N / 4; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = l + (1 << i) - 1;
        } while (r > N);
        shuffle(a + l, a + r + 1, Rand);
    }
    for (int i = 1; i <= N / 1000; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = l + Rand() % 100;
        } while (r > N);
        sort(a + l, a + r + 1);
    }
    gen_write();
}
void gen2(int N_) {
    N = N_;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % P;
    }
    gen_write();
}

int main() {
    gen1(10), gen1(10), gen1(10);
    gen1(5000), gen1(5000), gen1(5000);
    gen2(200000);
    gen1(500000, 11);
    gen1(500000), gen1(500000);
    return 0;
}