#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int INF32 = 0x7fffffff;

int N, M;
int a[MAX_N], b[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        int op, l, r, k, p, x, res;
        scanf("%d", &op);
        if (op == 1) {
            scanf("%d%d%d", &l, &r, &x);
            res = 0;
            for (int j = l; j <= r; j ++) res += a[j] < x;
            printf("%d\n", res + 1);
        } else if (op == 2) {
            scanf("%d%d%d", &l, &r, &k);
            res = 0;
            for (int j = l; j <= r; j ++) b[j] = a[j];
            sort(b + l, b + r + 1);
            printf("%d\n", b[l + k - 1]);
        } else if (op == 3) {
            scanf("%d%d", &p, &x);
            a[p] = x;
        } else if (op == 4) {
            scanf("%d%d%d", &l, &r, &x);
            res = -INF32;
            for (int j = l; j <= r; j ++) {
                res = a[j] < x && res < a[j] ? a[j] : res;
            }
            printf("%d\n", res);
        } else {
            scanf("%d%d%d", &l, &r, &x);
            res = INF32;
            for (int j = l; j <= r; j ++) {
                res = a[j] > x && res > a[j] ? a[j] : res;
            }
            printf("%d\n", res);
        }
    }
    return 0;
}