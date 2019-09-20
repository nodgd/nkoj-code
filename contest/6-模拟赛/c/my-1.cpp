#include <bits/stdc++.h>

int main() {
    using namespace std;
    const int MAX_N = 100000 + 5;
    int N, K, M;
    static int x[MAX_N], y[MAX_N], r[MAX_N];
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &x[i], &y[i]);
        r[i] = i;
    }
    M = 0;
    for (int i = 1; i <= N; i ++) {
        M += x[i] <= x[K];
    }
    auto cmp = [&] (int a, int b) {
        return y[a] < y[b];
    };
    sort(r + 1, r + 1 + N, cmp);
    if (M * 2 - 1 == N) {
        printf("%d\n", r[M]);
    } else if (r[M] < r[N - M + 1]) {
        printf("%d\n%d\n", r[M], r[N - M + 1]);
    } else {
        printf("%d\n%d\n", r[N - M + 1], r[M]);
    }
    return 0;
}