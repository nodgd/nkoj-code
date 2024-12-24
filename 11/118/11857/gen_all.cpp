#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x118b);
int sid, pid;
char fn[1000];

const int MAX_N = 5000 + 5;

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int A = 1e9;
    int Kmax = 1e6;
    static int K, a[MAX_N], Bn, b[MAX_N];
    
    for (int i = 1; i <= N; i ++) b[i] = 0;
    if (Ty == 1) {
        Bn = 1, b[1] = N;
    } else if (Ty == 2) {
        Bn = min(N, 5);
        for (int i = 1; i <= N; i ++) b[Rand() % Bn + 1] ++;
    } else if (Ty == 3) {
        Bn = N / 2;
        for (int i = 1; i <= Bn; i ++) b[i] = 2;
        if (N & 1) b[++ Bn] = 1;
    } else if (Ty == 4) {
        Bn = N;
        for (int i = 1; i <= N; i ++) b[i] = 1;
    } else if (Ty == 5) {
        Bn = N;
        for (int i = 1; i <= N; i ++) b[Rand() % i + 1] ++;
    }
    sort(b + 1, b + 1 + Bn, greater<int>());
    for (; !b[Bn]; Bn --);

    do {
        K = Rand() % Kmax + 1;
    } while (K < Bn || 1ll * K * N > A);
    for (int i = 1, k = 1; i <= Bn; i ++) {
        for (int j = 0; j < b[i]; j ++) {
            a[k ++] = i + j * K;
        }
    }
    sort(a + 1, a + 1 + N);
    assert(a[N] <= A);
    for (int i = 1; i <= N; i ++) assert(a[i - 1] < a[i]);

    fprintf(f, "%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    gen_one(1, 1);
    gen_one(2, 1);
    gen_one(2, 4);

    gen_one(10, 1);
    gen_one(10, 2);
    gen_one(10, 3);
    gen_one(10, 4);
    gen_one(10, 5);

    sid = 2, pid = 0;
    gen_one(400, 1);
    gen_one(400, 2);
    gen_one(400, 3);
    gen_one(400, 4);
    gen_one(400, 5);

    sid = 3, pid = 0;
    gen_one(1000, 1);
    gen_one(1000, 2);
    gen_one(1000, 3);
    gen_one(1000, 4);
    gen_one(1000, 5);

    sid = 4, pid = 0;
    gen_one(5000, 1);
    gen_one(5000, 2);
    gen_one(5000, 3);
    gen_one(5000, 4);
    gen_one(5000, 5);
    
    return 0;
}