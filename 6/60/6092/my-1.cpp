#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;

const int MAX_N = 1000000 + 5;

int N;
u64 a[MAX_N], f[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%llu", &a[i]);
    }
    f[1] = a[1];
    for (int i = 2; i <= N; i ++) {
        u64 b;
        scanf("%llu", &b);
        f[i] = f[i - 1] + a[i];
        f[i] = f[i] > f[i - 2] + b ? f[i - 2] + b : f[i];
    }
    printf("%llu\n", f[N]);
    return 0;
}