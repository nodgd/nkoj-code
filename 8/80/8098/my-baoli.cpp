#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N, M, a[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        int op, l, r, v;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1) {
            scanf("%d", &v);
            for (int j = l; j <= r; j ++) {
                a[j] = v;
            }
        } else {
            long long qx = 0, qxx = 0, qxi = 0;
            for (int j = l; j <= r; j ++) {
                qx += a[j], qxx += 1ll * a[j] * a[j], qxi += 1ll * j * a[j];
            }
            double x = 1.0 * qxi / qx - 0.5, y = 0.5 * qxx / qx;
            printf("%.3lf %.3lf\n", x, y);
        }
    }
    return 0;
}