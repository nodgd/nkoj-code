#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 200000 + 5;
const int MAX_M = 500000 + 5;
const int MAX_Q = 4000000 + 5;

int N, M, L;
int a[MAX_N], ap[MAX_N][2], A, ar[MAX_N], ai[MAX_N];
long long ans;
struct Edge {
    int x, y, z;
    bool operator < (const Edge &e) const {
        return z < e.z;
    }
} e[MAX_M];
int n, fath[MAX_N << 1];
int son[MAX_N << 1][2], siz[MAX_N << 1], val[MAX_N << 1];
int dfn[MAX_N << 1][2], dfn_, vid[MAX_N];
struct Query {
    int xl, xr, y, val;
    bool operator < (const Query &q) {
        return y < q.y;
    }
} q[MAX_Q];
int Q, c[MAX_N];

bool cmp_by_a(int i, int j) {
    return a[i] < a[j];
}
int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
void dfs(int u) {
    if (u <= N) {
        dfn[u][0] = dfn[u][1] = ++ dfn_;
        vid[dfn_] = u;
        siz[u] = 1;
    } else {
        dfn[u][0] = dfn_ + 1;
        dfs(son[u][0]);
        dfs(son[u][1]);
        dfn[u][1] = dfn_;
        siz[u] = siz[son[u][0]] + siz[son[u][1]];
        ans += 1ll * val[u] * siz[son[u][0]] * siz[son[u][1]];
        if (L) {
            int c = siz[son[u][0]] < siz[son[u][1]];
            int il = dfn[son[u][c ^ 1]][0], ir = dfn[son[u][c ^ 1]][1];
            int xl = dfn[son[u][c]][0] - 1, xr = dfn[son[u][c]][1];
            for (int i = il; i <= ir; i ++) {
                q[++ Q] = (Query) {xl, xr, ap[vid[i]][1], val[u]};
                q[++ Q] = (Query) {xl, xr, ap[vid[i]][0], -val[u]};
            }
        }
    }
}

int main() {
    freopen("commu.in", "r", stdin);
    freopen("commu.out", "w", stdout);
    N = read_int();
    M = read_int();
    L = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ai[i] = i;
    }
    sort(ai + 1, ai + 1 + N, cmp_by_a);
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[ai[i]];
    }
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    ar[0] = INT_MIN, ar[A + 1] = INT_MAX;
    for (int i = 1; i <= N; i ++) {
        ap[i][0] = upper_bound(ar, ar + A + 2, a[i] - L) - ar - 1;
        ap[i][1] = lower_bound(ar, ar + A + 2, a[i] + L) - ar - 1;
        a[i] = lower_bound(ar, ar + A + 2, a[i]) - ar;
    }
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
    }
    sort(e + 1, e + 1 + M);
    for (int i = 1; i <= N * 2 - 1; i ++) {
        fath[i] = i;
    }
    n = N;
    for (int i = 1; i <= M && n < N * 2 - 1; i ++) {
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            int k = ++ n;
            fath[x] = fath[y] = k;
            son[k][0] = x;
            son[k][1] = y;
            val[k] = e[i].z;
        }
    }
    dfs(n);
    if (L) {
        sort(q + 1, q + 1 + Q);
        for (int k = 1, i = 1; k <= Q; k ++) {
            for (; i <= N && a[ai[i]] <= q[k].y; i ++) {
                for (int j = dfn[ai[i]][0]; j <= N; j += j & -j) {
                    c[j] ++;
                }
            }
            int cnt = 0;
            for (int j = q[k].xr; j >= 1; j -= j & -j) {
                cnt += c[j];
            }
            for (int j = q[k].xl; j >= 1; j -= j & -j) {
                cnt -= c[j];
            }
            ans -= 1ll * cnt * q[k].val;
        }
    }
    printf("%lld\n", ans);
    return 0;
}