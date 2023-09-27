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
vector<int> divisor[MAX_N], dver[MAX_N], dall;
int dvis[MAX_N], dvis_;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int dfn[MAX_N][2], dfn_, ver[MAX_N];
i64 ans, ans_d;
vector<pair<int,int>> f, ans_f;

void init_divisor() {
    for (int i = 2; i <= V_MAX; i ++) {
        for (int j = i; j <= V_MAX; j += i) {
            divisor[j].push_back(i);
        }
    }
}
void dfs_init(int u, int fa) {
    ver[++ dfn_] = u;
    dfn[u][0] = dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
        }
    }
    dfn[u][1] = dfn_;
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
        }
        dfs_init(1, 0);
        for (int i = N; i >= 1; i --) {
            int x = ver[i];
            for (int d: divisor[ax[x]]) {
                dver[d].push_back(x);
                dall.push_back(d);
            }
        }

        dvis_ ++;
        for (int d: dall) {
            if (dvis[d] == dvis_) continue;
            dvis[d] = dvis_;
            auto &p = dver[d];
            if (p.empty()) continue;
            for (int x: p) {
                int dfn_r = dfn[x][1];
                i64 t = 0;
                for (auto it = f.rbegin(); it != f.rend() && it->first <= dfn_r; it ++) {
                    if ((t += it->second) > av[x]) break;
                }
                if (t < av[x]) {
                    for (; f.size() && f.back().first <= dfn_r; f.pop_back());
                    f.push_back(make_pair(dfn[x][0], av[x]));
                }
            }
            i64 s = 0;
            for (auto it = f.begin(); it != f.end(); it ++) s += it->second;
            if (ans < s * d) {
                ans = s * d;
                ans_d = d;
                ans_f.swap(f);
            }
            f.clear();
        }
        printf("%lld %lld\n", ans, ans_d);
        int n = ans_f.size();
        printf("%d\n", n);
        for (int i = 0; i < n; i ++) {
            printf("%d%c", ver[ans_f[i].first], i + 1 < n ? ' ' : '\n');
        }

        ans = 0, dfn_ = 0;
        for (int i = 1; i <= N; i ++) elast[i] = 0;
        for (int d: dall) dver[d].clear();
        dall.clear();
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}