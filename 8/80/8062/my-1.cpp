#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        int op, l, r, x, y;
        scanf("%d%d%d%d%d", &op, &l, &r, &x, &y);
        if (op == 1) {
            for (register int j = l; j <= r; j ++) {
                if (a[j] == x) a[j] = y;
            }
        } else {
            register int tx = -1e9, ty = -1e9, res = 1e9;
            for (register int j = l; j <= r; j ++) {
                if (a[j] == x) res = min(res, j - ty), tx = j;
                if (a[j] == y) res = min(res, j - tx), ty = j;
            }
            printf("%d\n", res == 1e9 ? -1 : res);
        }
        // printf("a=");
        // for (int j = 1; j <= N; j ++) printf("%d%c", a[j], j < N ? ' ' : '\n');
    }
    return 0;
}