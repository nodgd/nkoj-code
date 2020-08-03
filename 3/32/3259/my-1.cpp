#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const int INF32 = 1e9;

int N, a[MAX_N], f[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        f[i] = -INF32;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; i + j <= N; j ++) {
            f[j] = max(f[j], a[i + j] - a[i]);
        }
    }
    for (int i = 1; i < N; i ++) {
        printf("%d\n", f[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}