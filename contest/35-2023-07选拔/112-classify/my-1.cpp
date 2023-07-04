#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int T, N, ans;
int a[MAX_N], al[MAX_N], ar[MAX_N], ac[MAX_N], f[MAX_N];


int main() {
    // freopen("classify.in", "r", stdin);
    // freopen("classify.out", "w", stdout);
    scanf("%d", &T);
    assert(1 <= T && T <= 5);
    for (; T --; ) {
        scanf("%d", &N);
        assert(1 <= N && N <= 2e5);
        for (int i = 1; i <= N; i ++) {
            al[i] = N + 1, ar[i] = 0;
            ac[i] = 0, f[i] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
            assert(1 <= a[i] && a[i] <= N);
            al[a[i]] = min(al[a[i]], i);
            ar[a[i]] = max(ar[a[i]], i);
            ac[a[i]] ++;
        }
        for (int i = 1; i <= N; i ++) {
            if (al[a[i]] == i) {
                f[ar[a[i]]] = f[i - 1] + ac[a[i]];
            }
            f[i] = max(f[i], f[i - 1]);
        }
        for (int i = 1; i <= N; i ++) {
            ac[i] = 0;
        }
        ans = f[N];
        for (int i = N, t = 0; i >= 1; i --) {
            t = max(t, ++ ac[a[i]]);
            ans = max(ans, f[i - 1] + t);
        }
        printf("%d\n", N - ans);
    }
    return 0;
}