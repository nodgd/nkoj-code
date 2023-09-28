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

typedef long long i64;
const int MAX_N = 100000 + 5;
const int V_MAX = 100000;

int T, N;
int ax[MAX_N], av[MAX_N];
vector<int> divisor[MAX_N], dall, ans_p;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
i64 ans, ans_d, f[MAX_N];

void init_divisor() {
    for (int i = 2; i <= V_MAX; i ++) {
        for (int j = i; j <= V_MAX; j += i) {
            divisor[j].push_back(i);
        }
    }
}
void dfs_solve(int u, int fa) {
    auto &d = divisor[ax[u]];
    int m = d.size();
    vector<i64> g(m, 0);
    for (int i = 0; i < m; i ++) {
        g[i] = f[d[i]];
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_solve(v, u);
        }
    }
    for (int i = 0; i < m; i ++) {
        f[d[i]] = max(f[d[i]], g[i] + av[u]);
        if (ans < f[d[i]] * d[i]) {
            ans = f[d[i]] * d[i];
            ans_d = d[i];
        }
    }
}
void dfs_method(int u, int fa) {
    i64 g = f[ans_d];
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_method(v, u);
        }
    }
    if (ax[u] % ans_d == 0 && f[ans_d] < g + av[u]) {
        for (; f[ans_d] > g; ans_p.pop_back()) {
            f[ans_d] -= av[ans_p.back()];
        }
        f[ans_d] += av[u];
        ans_p.push_back(u);
    }
}

int main() {
    init_divisor();
    for (T = read_int(); T --; ) {
        N = read_int();
        for (int i = 1, j = 1; i < N; i ++) {
            int x = read_int(), y = read_int();
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        for (int i = 1; i <= N; i ++) {
            ax[i] = read_int(), av[i] = read_int();
            for (int d: divisor[ax[i]]) {
                dall.push_back(d);
            }
        }

        dfs_solve(1, 0);
        f[ans_d] = 0;
        dfs_method(1, 0);

        assert(ans > 0);
        printf("%lld %lld\n", ans, ans_d);
        int n = ans_p.size();
        printf("%d\n", n);
        for (int i = 0; i < n; i ++) {
            printf("%d%c", ans_p[i], i + 1 < n ? ' ' : '\n');
        }

        ans = 0;
        for (int i = 1; i <= N; i ++) elast[i] = 0;
        for (int d: dall) f[d] = 0;
        dall.clear(), ans_p.clear();
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}