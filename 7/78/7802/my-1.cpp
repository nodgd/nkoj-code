#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, K, n;
int a[MAX_N], c[MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        if (!n || a[i] != a[n]) {
            a[++ n] = a[i], c[n] = 1;
        } else {
            c[n] ++;
        }
    }
    sort(c + 1, c + 1 + n);
    int ans = 0;
    for (int i = 1; i <= n - K; i ++) {
        ans += c[i];
    }
    printf("%d\n", ans);
    return 0;
}