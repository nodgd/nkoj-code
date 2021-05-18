#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, ans, a[MAX_N], b[MAX_N], c[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) scanf("%d", &a[i]);
    ans = N;
    for (int i = 1, j, k; i <= N; i ++) {
        for (j = i, k = 0; !b[j]; j = a[j], k ++) {
            b[j] = i, c[j] = k;
        }
        if (b[j] == i) ans = min(ans, k - c[j]);
    }
    printf("%d\n", ans);
    return 0;
}