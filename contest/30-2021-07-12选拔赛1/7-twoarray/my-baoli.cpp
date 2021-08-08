#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 45000 + 5;

int N, M, Q;
int a[MAX_N], b[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &b[i]);
    }
    scanf("%d", &Q);
    for (; Q --; ) {
        int l, r, p, q, u, v, ans = 0;
        scanf("%d%d%d%d%d%d", &l, &r, &p, &q, &u, &v);
        for (int i = l; i <= r; i ++) {
            for (int j = p; j <= q; j ++) {
                if (u <= a[i] * b[j] && a[i] * b[j] <= v) {
                    ans ++;
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}