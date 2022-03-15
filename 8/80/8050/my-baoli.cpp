#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, A;
int a[MAX_N], ar[MAX_N], c[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    for (int i = 1; i <= M; i ++) {
        int l, r;
        scanf("%d%d", &l, &r);
        long long ans = 0;
        for (int i = l; i <= r; i ++) {
            for (int j = a[i] + 1; j <= A; j += j & -j) ans += c[j];
            for (int j = a[i]; j >= 1; j -= j & -j) c[j] ++;
        }
        for (int j = 1; j <= A; j ++) c[j] = 0;
        printf("%lld\n", ans);
    }
    return 0;
}