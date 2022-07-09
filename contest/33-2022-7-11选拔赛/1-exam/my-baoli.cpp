#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, Q;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], dep[MAX_N];
int n, n_, pth[MAX_N], pth_[MAX_N];
int d[MAX_N];

void dfs_init(int u, int fa) {
    fath[u] = fa;
    dep[u] = dep[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa) {
            dfs_init(ey[j], u);
        }
    }
}
void get_path(int x, int y) {
    n = n_ = 0;
    for (; dep[x] > dep[y]; x = fath[x]) {
        pth[++ n] = x;
    }
    for (; dep[x] < dep[y]; y = fath[y]) {
        pth_[++ n_] = y;
    }
    for (; x != y; x = fath[x], y = fath[y]) {
        pth[++ n] = x, pth_[++ n_] = y;
    }
    pth[++ n] = x;
    for (; n_; n_ --) {
        pth[++ n] = pth_[n_];
    }
}

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &d[i]);
    }
    dfs_init(1, 0);
    for (int i = 1; i <= Q; i ++) {
        int x, y, s;
        scanf("%d%d%d", &x, &y, &s);
        get_path(x, y);
        for (int j = 1; j <= n; j ++) {
            s = max(s + d[pth[j]], 0);
            if (j < n) s = sqrt(s);
        }
        printf("%d\n", s);
    }
    return 0;
}