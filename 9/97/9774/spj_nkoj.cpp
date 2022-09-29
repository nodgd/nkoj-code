int jans = 0x0;

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <string>
#include <set>

using namespace std;

#define rep(i, l, r) for(int i = (l); i <= (r); i++)
#define per(i, r, l) for(int i = (r); i >= (l); i--)
#define mem(a, b) memset(a, b, sizeof a)
#define For(i, l, r) for(int i = (l), i##e = (r); i < i##e; i++)
#define pb push_back

typedef long long ll;
const int inf = 0x3f3f3f3f;

FILE *fin, *fout;

int score;
string report;

void quit(string report) {
    printf("%.10lf\n", score * 0.1);
    // printf("%s\n", report.c_str());
    exit(0);
}

namespace solution {
    const int N = 3e5 + 5, M = 1 << 20;

    int n, now, ans = inf, p[N], d[N];
    pair<int, int> E[N << 1];
    int eid, he[N], in[N], q[N], lv[N];
    struct { 
        int v, n; 
    } e[N * 3];
    inline void add(int u, int v) {
        e[++eid] = {v, he[u]}, he[u] = eid, in[v]++;
    }
    struct node {
        int a, b, c, d, i;
        friend bool operator<(const node& a, const node& b) {
            auto va = (a.b * ll(a.c - now) + a.d * ll(now - a.a)) * __int128(b.c - b.a);
            auto vb = (b.b * ll(b.c - now) + b.d * ll(now - b.a)) * __int128(a.c - a.a);
            return va < vb;
        }
        inline void norm() { if(a > c) swap(a, c), swap(b, d); }
        inline void change() { swap(a, b), swap(c, d), norm(); }
    } a[N], b[N];
    set<node>::iterator pos[N];
    int g[N << 1], c[M << 1][4];
    inline void pu(int o) {
        c[o][0] = max({c[o][1], c[o << 1][0], c[o << 1 | 1][0]});
        c[o][2] = max({c[o][3], c[o << 1][2], c[o << 1 | 1][2]});
    }
    pair<bool, bool> checkmax(int l, int r, int v) {
        l += M - 1, r += M;
        bool res0 = 0, res2 = 0;
        for(int i = l + 1; i > 1; i >>= 1) res0 |= c[i][1] > v, res2 |= c[i][3] > -v;
        for(int i = r - 1; i > 1; i >>= 1) res0 |= c[i][1] > v, res2 |= c[i][3] > -v;
        for(; l ^ r ^ 1; pu(l >>= 1), pu(r >>= 1)) {
            if(~l & 1) {
                l ^= 1;
                c[l][0] > v ? res0 = 1 : c[l][0] = v;
                c[l][1] = max(c[l][1], v);
                c[l][2] > -v ? res2 = 1 : c[l][2] = -v;
                c[l][3] = max(c[l][3], -v);
            }
            if(r & 1) {
                r ^= 1;
                c[r][0] > v ? res0 = 1 : c[r][0] = v;
                c[r][1] = max(c[r][1], v);
                c[r][2] > -v ? res2 = 1 : c[r][2] = -v;
                c[r][3] = max(c[r][3], -v);
            }
        }
        while(l > 1) pu(l >>= 1);
        return {res0, res2};
    }
    void solve(int up, int down) {
        int m = 0, k;
        rep(i, 1, n) E[++m] = {a[i].a, i}, E[++m] = {a[i].c, -i};
        sort(E + 1, E + m + 1);
        eid = 0, mem(he, 0), mem(in, 0);
        set<node> s;
        rep(i, 1, m) {
            // tie(now, k) = E[i];
            now = E[i].first, k = E[i].second;
            if(k > 0) {
                auto it = s.insert(a[k]).first;
                pos[k] = it;
                if(it != s.begin()) add(prev(it)->i, k);
                if(++it != s.end()) add(k, it->i);
            } else {
                auto it = s.erase(pos[-k]);
                if(it != s.begin() && it != s.end()) add(prev(it)->i, it->i);
            }
        }
        int l = 1, r = 0;
        rep(i, 1, n) if(!in[i]) q[lv[i] = ++r] = i;
        while(l <= r) {
            int u = q[l++];
            for(int i = he[u]; i; i = e[i].n) {
                int v = e[i].v;
                if(!--in[v]) q[lv[v] = ++r] = v;
            }
        }
        m = 0;
        rep(i, 1, n) g[++m] = a[i].a, g[++m] = a[i].c;
        sort(g + 1, g + m + 1);
        m = unique(g + 1, g + m + 1) - g - 1;
        mem(c, 192);
        per(i, n, 1) {
            int l = lower_bound(g + 1, g + m + 1, a[i].a) - g;
            int r = lower_bound(g + 1, g + m + 1, a[i].c) - g;
            // auto [res0, res2] = checkmax(l, r, lv[i]);
            auto res__ = checkmax(l, r, lv[i]);
            auto res0 = res__.first, res2 = res__.second;
            if(d[i] == up && res0) ans = min(ans, i);
            if(d[i] == down && res2) ans = min(ans, i);
        }
    }
    int main() {
        fscanf(fin, "%d", &n);
        rep(i, 1, n) {
            fscanf(fin, "%d%d%d%d", &b[i].a, &b[i].b, &b[i].c, &b[i].d);
        }
        static bool vis[N];
        rep(i, 1, n) {
            if (fscanf(fout, "%d%d", &p[i], &d[i]) != 2 ||
                p[i] < 1 || p[i] > n || q[i] < 0 || q[i] > 3) {
                quit(report + "invalid output.");
            }
            vis[p[i]] = 1, a[i] = b[p[i]], a[i].i = i, a[i].norm();
        }
        rep(i, 1, n) {
            if(!vis[i]) {
                quit(report + "invalid output.");
            }
        }
        solve(1, 3);
        rep(i, 1, n) a[i].change();
        solve(2, 0);
        return ans;
    }
}
int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    int pans;
    if (fscanf(fout, "%d", &pans) != 1) {
        quit("invalid output.");
    }
    if(pans == jans) {
        score += 5;
        report += "the first answer is correct!\n";
    } else {
        report += "the first answer is wrong.\n";
    }
    int first = solution::main();
    if(first == inf) {
        score += 5;
        report += "the second answer is correct!\n";
    } else {
        report += "the second answer is wrong.\n";
    }
    quit(score == 10 ? "Accepted" : report);
    return 0;
}