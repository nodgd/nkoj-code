#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
int a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);

    double ans1 = 1e100, ans2 = -1e100;
    int i1, i2, i3;
    int j1, j2, j3;
    auto upd = [&] (int &x, int &y, int &z) {
        double u = 1.0 / (1ll * x * y);
        double v = 1.0 / (1ll * x * z);
        double w = 1.0 / (1ll * y * z);
        double s = u + v + w;
        if (ans1 > s) {
            ans1 = s;
            i1 = &x - a;
            i2 = &y - a;
            i3 = &z - a;
        }
        if (ans2 < s) {
            ans2 = s;
            j1 = &x - a;
            j2 = &y - a;
            j3 = &z - a;
        }
    };

    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            for (int k = j + 1; k <= N; k ++) {
                upd(a[i], a[j], a[k]);
            }
        }
    }
    printf("%.15lf\n", ans1);
    printf("%.15lf\n", ans2);

    int p = lower_bound(a + 1, a + 1 + N, 0) - a;
    printf("N=%d, p=%d\n", N, p);
    printf("i1=%d, i2=%d, i3=%d\n", i1, i2, i3);
    printf("j1=%d, j2=%d, j3=%d\n", j1, j2, j3);
    for (int i = 1; i <= N; i ++) {
        if (i == p) printf("\n");
        printf("a[%d]=%d\n", i, a[i]);
    }
    return 0;
}