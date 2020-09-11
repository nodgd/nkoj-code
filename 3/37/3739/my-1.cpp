#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int P = 19991202;
//const int P = 19260817;

int N, K, a[MAX_N], f[MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    f[0] = 1, f[1] = 2;
    for (int i = 2, j = 0; i <= N; i ++) {
        for (; j < i && a[i] - a[j + 1] > K; j ++);
        f[i] = f[j] + f[i - 1];
        f[i] -= f[i] >= P ? P : 0;
    }
    int ans = f[N] - N - 1;
    ans += ans < 0 ? P : 0;
    printf("%d\n", ans);
    return 0;
}