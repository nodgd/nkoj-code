#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q, K, op;
int a[MAX_N];
int b[MAX_N];

int main() {
    srand(time(0));
    N = 100000;
    Q = N;
    K = 30;
    a[1] = (1 << K) - 1;
    for (int j = 1, v; j <= 1; j ++) {
        do {
            v = rand() % K;
        } while (~a[1] >> v & 1);
        a[1] ^= 1 << v;
    }
    for (int i = 2; i <= N; i ++) {
        int j = 1;
        if (rand() % 100 == 0) j += rand() % 10 + 1;
        a[i] = a[i - 1] << j | a[i - 1] >> K - j;
        a[i] &= (1 << K) - 1;
    }
    /*
    for (int i = 1; i <= N; i ++) {
        a[i] = (1 << K) - 1 ^ 1 << i % K;
    }
    */

    string fn = "datax.in";
    FILE *f = fopen(fn.c_str(), "w");
    fprintf(f, "%d %d\n", N, op);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int l = rand() << 15 | rand();
        int r = rand() << 15 | rand();
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    return 0;
}