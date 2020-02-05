#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 50 + 5;

int N, a[MAX_N];
i64 K, f[MAX_N];

int main() {
    scanf("%d%lld", &N, &K);
    f[0] = 1;
    f[1] = 1;
    for (int i = 2; i <= N; i ++) {
        f[i] = f[i - 1] + f[i - 2];
    }
    for (int i = 1; i <= N;) {
        if (K <= f[N - i]) {
            a[i] = i;
            i ++;
        } else {
            K -= f[N - i];
            a[i] = i + 1;
            a[i + 1] = i;
            i += 2;
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}