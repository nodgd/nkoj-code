#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;

int N;
int fath[MAX_N], siz[MAX_N];
i64 f[MAX_N], f1;
pair<i64,int> a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &f[i]);
        a[i].first = f[i];
        a[i].second = i;
    }
    sort(a + 1, a + 1 + N);
    for (int i = 2; i <= N; i ++) {
        if (a[i].first == a[i - 1].first) {
            fprintf(stderr, "i=%d, first=%lld\n", i, a[i].first);
        }
    }
    for (int i = N; i > 1; i --) {
        int u = a[i].second;
        f1 += ++ siz[u];
        i64 f_fa = f[u] + siz[u] * 2 - N;
        int j = lower_bound(a + 1, a + 1 + N, make_pair(f_fa, 0)) - a;
        // fprintf(stderr, "i=%d, f[i]=%lld, siz[i]=%d,  j=%d, f_fa=%lld, a[j].first=%lld\n", i, f[i], siz[i], j, f_fa, a[j].first);
        if (j >= i || a[j].first != f_fa) {
            printf("-1\n");
            return 0;
        }
        int v = a[j].second;
        fath[u] = v;
        siz[v] += siz[u];
    }
    if (f1 != a[1].first) {
        printf("-1\n");
        return 0;
    }
    for (int i = N; i > 1; i --) {
        int u = a[i].second;
        printf("%d %d\n", u, fath[u]);
    }
    return 0;
}