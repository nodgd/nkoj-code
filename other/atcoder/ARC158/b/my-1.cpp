#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int MAX_A = 2000000 + 5;

int N, a[MAX_N];
int cnt[MAX_A];
int n, b[20];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    int p = lower_bound(a + 1, a + 1 + N, 0) - a;
    if (p <= 7) {
        for (int i = 1; i < p; i ++) b[++ n] = a[i];
    } else {
        for (int i = 1; i <= 3; i ++) b[++ n] = a[i];
        for (int i = 1; i <= 3; i ++) b[++ n] = a[p - i];
    }
    if (N - p <= 6) {
        for (int i = p; i <= N; i ++) b[++ n] = a[i];
    } else {
        for (int i = 0; i < 3; i ++) b[++ n] = a[N - i];
        for (int i = 0; i < 3; i ++) b[++ n] = a[p + i];
    }
    double ans1 = 1e100, ans2 = -1e100;
    auto upd = [&] (int x, int y, int z) {
        double u = 1.0 / (1ll * x * y);
        double v = 1.0 / (1ll * x * z);
        double w = 1.0 / (1ll * y * z);
        double s = u + v + w;
        ans1 = min(ans1, s);
        ans2 = max(ans2, s);
    };
    for (int i = 1; i <= n; i ++) {
        for (int j = i + 1; j <= n; j ++) {
            for (int k = j + 1; k <= n; k ++) {
                upd(b[i], b[j], b[k]);
            }
        }
    }

    printf("%.15lf\n", ans1);
    printf("%.15lf\n", ans2);
    return 0;
}