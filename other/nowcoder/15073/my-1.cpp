#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, A[MAX_N];
struct Require {
    int op, l, r, x;
    bool operator < (const Require &t) const {
        return r < t.r || r == t.r && l > t.l;
    }
} b[MAX_N];
int a[MAX_N], c[2][MAX_N], fa[MAX_N];

int get(int i) {
    return i == fa[i] ? i : fa[i] = get(fa[i]);
}
void add(int s[], int j) {
    fa[j] = j - 1;
    for (; j <= N; j += j & -j) s[j] ++;
}
int sum(int s[], int l, int r) {
    int res = 0;
    for (int i = r; i >= 1; i -= i & -i) res += s[i];
    for (int i = l - 1; i >= 1; i -= i & -i) res -= s[i];
    return res;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d%d", &b[i].op, &b[i].l, &b[i].r, &b[i].x);
        b[i].op &= 1;
    }
    sort(b + 1, b + 1 + M);
    for (int k = 0; k < 20; k ++) {
        for (int i = 1; i <= N; i ++) {
            a[i] = -1, c[0][i] = c[0][i] = 0, fa[i] = i;
        }
        for (int i = M; i >= 1; i --) {
            int x = b[i].x >> k & 1;
            if (b[i].op == x) continue;
            for (int j = b[i].r; (j = get(j)) >= b[i].l; ) {
                if (a[j] != -1) break;
                a[j] = x, add(c[x], j);
            }
        }
        for (int i = 1; i <= M; i ++) {
            int x = b[i].x >> k & 1;
            if (b[i].op != x) continue;
            int t = sum(c[x], b[i].l, b[i].r);
            if (t) continue;
            int j = get(b[i].r), jj = j ? get(j - 1) : 0;
            if (jj >= b[i].l) continue;
            a[j] = x, add(c[x], j);
        }
        for (int i = 1, t = 0; i <= N; i ++) {
            if (a[i] < 0) a[i] = t, t ^= 1;
            A[i] |= a[i] << k;
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", A[i], i < N ? ' ' : '\n');
    }
    return 0;
}