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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N, M;
char color[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int dfn[MAX_N], dfn_, low[MAX_N], de[MAX_N], deg[MAX_N];
int n, K, bad_l, bad_r;
stack<int> st;
int trs[MAX_N << 1], trb[MAX_N << 1], f[MAX_N << 1], ans[MAX_N];
int p2[MAX_N];

void dfs_tarjan(int u, int fa) {
    dfn[u] = low[u] = ++ dfn_;
    n += f[u] = color[u] == '1';
    st.push(u);
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!dfn[v]) {
            dfs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
        } else if (v != fa) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (fa && low[u] >= dfn[fa]) {
        int x = N + ++ K, v;
        do {
            v = st.top(), st.pop();
            deg[v] ++, f[x] += f[v];
            trb[v] = trs[x], trs[x] = v;
        } while (v != u);
        deg[fa] ++, f[fa] += f[x];
        trb[x] = trs[fa], trs[fa] = x;
    }
}

int main() {
    for (int i = p2[0] = 1; i < MAX_N; i ++) {
        p2[i] = p2[i - 1] << 1, p2[i] -= p2[i] >= P ? P : 0;
    }
    int T = read_int();
    while (T --) {
        N = read_int(), M = read_int();
        for (int i = 1, j = 1; i <= M; i ++) {
            int x = read_int(), y = read_int();
            de[x] ++, de[y] ++;
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y]; elast[y] = j ++;
        }
        read_string(color + 1);
        int ansb = 0, ans0 = 0;
        bad_l = bad_r = 0;
        for (int i = 1; i <= N; i ++) {
            if (!dfn[i]) {
                ansb ++, n = 0;
                dfs_tarjan(i, 0);
                if (n & 1) {
                    ans0 ++;
                    bad_l = dfn[i];
                    bad_r = dfn_;
                }
            }
        }
        if (ans0 <= 1) {
            for (int i = 1; i <= N; i ++) {
                if (ans0 && (dfn[i] < bad_l || bad_r < dfn[i])) continue;
                char exp_color = '0' + (bad_l <= dfn[i] && dfn[i] <= bad_r);
                if (color[i] != exp_color) continue;
                int ok = 1;
                for (int v = trs[i]; v && ok; v = trb[v]) {
                    ok &= ~f[v] & 1;
                }
                if (ok) ans[i] = p2[(M - de[i]) - (N - 1) + (ansb + deg[i] - 1)];
            }
        }
        printf("%d ", ans0 == 0 ? p2[M - N + ansb] : 0);
        for (int i = 1; i <= N; i ++) {
            printf("%d%c", ans[i], i < N ? ' ' : '\n');
        }

        for (int i = 1; i <= N; i ++) elast[i] = 0;
        for (int i = 1; i <= N; i ++) de[i] = 0;
        for (int i = 1; i <= N; i ++) dfn[i] = 0;
        for (int i = 1; i <= N; i ++) deg[i] = 0;
        for (int i = 1; i <= N + K; i ++) trs[i] = 0;
        for (int i = 1; i <= N + K; i ++) f[i] = 0;
        for (int i = 1; i <= N; i ++) ans[i] = 0;
        K = 0, dfn_ = 0;
    }
    return 0;
}