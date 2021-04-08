#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, A;
int a[MAX_N], c[MAX_N];

int query(int op, int l, int r, int x) {
    int res = 0;
    for (int i = l; i <= r; i ++) c[a[i]] ++;
    if (op == 1) {
        for (int i = l; i <= r && !res; i ++) {
            if (a[i] >= x) res |= c[a[i] - x];
        }
    } else if (op == 2) {
        for (int i = l; i <= r && !res; i ++) {
            if (a[i] <= x) res |= c[x - a[i]];
        }
    } else if (op == 3) {
        if (x == 0) {
            res = c[0];
        } else {
            for (int i = l; i <= r && !res; i ++) {
                if (a[i] && x % a[i] == 0) res |= c[x / a[i]];
            }
        }
    } else {
        if (x == 0) {
            res = c[0] && r - l + 1 > c[0];
        } else {
            for (int i = l; i <= r && !res; i ++) {
                if (a[i] && 1ll * a[i] * x <= A) res |= c[x * a[i]];
            }
        }
    }
    for (int i = l; i <= r; i ++) c[a[i]] = 0;
    return res > 0;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        A = max(A, a[i]);
    }
    for (int ii = 1; ii <= M; ii ++) {
        int op, l, r, x;
        scanf("%d%d%d%d", &op, &l, &r, &x);
        int res = query(op, l, r, x);
        printf(res ? "TAK\n" : "NIE\n");
        fflush(stdout);
    }
    return 0;
}