#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int L, N, K, ans;
int a[MAX_N];

int main() {
    scanf("%d%d%d", &L, &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    int p = -1e9;
    for (int i = 1; i <= N; i ++) {
        if (a[i] - p > K) {
            p = a[i] + K;
            ans ++;
        }
    }
    printf("%d\n", ans);
    return 0;
}