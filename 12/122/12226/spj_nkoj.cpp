#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 100000 + 5;

int N, K;
i64 a[5][MAX_N], b[MAX_N];
i64 Ans, ans;

namespace std_by_zqs2020 {
    // http://oj.daimayuan.top/submission/2593218
    typedef long long ll;
    const ll INF = 1e18;
    struct node {
        int v, id;
        inline bool operator < (const node &rhs) const {return v < rhs.v;}
    } s[100005][5];
    ll used[5], w1[5], w2[5][5], rem[5], ans[100005], rw1[5], rw2[5][5], c[5];
    int n, k;
    void add(int x, int y, int mx) {w2[min(x, y)][max(x, y)] += mx;}
    bool check(ll mid) {
        for (int i = 0; i < 5; ++ i) {
            memset(rw1, 0, sizeof rw1), memset(rw2, 0, sizeof rw2);
            for (int j = 0; j < 5; ++ j) rem[j] = mid - used[j];
            ll alltag = 0;
            for (int j = 0; j < 5; ++ j) if (i != j) {
                ll t = w2[min(i, j)][max(i, j)];
                rem[i] += t + t, rem[j] += t + t, alltag += t;
                rw2[min(i, j)][max(i, j)] = t;
            }
            ll mn = INF;
            for (int j = 0; j < 5; ++ j) {
                rem[j] -= alltag;
                if (i != j) mn = min(mn, rem[j]);
            }
            ll t = max(0ll, min(w1[i], -rem[i]));
            rw1[i] = t;
            if (rem[i] + t >= 0 && mn >= t) return true;
        }
        for (int i = 0; i < 5; ++ i) {
            for (int j = 0; j < 5; ++ j) rem[j] = mid - used[j];
            memset(rw1, 0, sizeof rw1), memset(rw2, 0, sizeof rw2);
            int needadd = 0, p = -1; ll cp = 0;
            for (int j = 0; j < 5; ++ j) if (i != j && rem[j] < 0) ++ needadd, p = j;
            if (needadd > 1) continue;
            memset(c, 0, sizeof c);
            bool flg = true;
            if (p != -1) {
                cp = c[p] = min(-rem[p], w2[min(i, p)][max(i, p)]);
                rem[i] += c[p], rem[p] += c[p];
                for (int j = 0; j < 5; ++ j) if (i != j && j != p) flg &= (rem[j] -= c[p]) >= 0;
                flg &= rem[p] >= 0;
            }
            if (!flg) continue;
            if (rem[i] >= 0) {
                for (int j = 0; j < 5; ++ j) if (i != j) rw2[min(i, j)][max(i, j)] = c[j];
                return true;
            }
            ll sum = -rem[i], used = 0;
            for (int k = 0; k < 5; ++ k) if (k != i) {
                ll t = rem[k] - sum;
                if (t < 0) t = 1 - t >> 1; else t = 0;
                if ((c[k] += t) > w2[min(i, k)][max(i, k)]) {flg = false; break;}
                used += t;
            }
            if (flg && used <= sum) {
                sum -= used;
                for (int k = 0; k < 5 && sum; ++ k) if (i != k) {
                    ll t = min(sum, w2[min(i, k)][max(i, k)] - c[k]);
                    c[k] += t, sum -= t;
                }
                if (!sum) {
                    for (int j = 0; j < 5; ++ j) if (i != j) rw2[min(i, j)][max(i, j)] = c[j];
                    return true;
                }
            }
            sum = 1 - rem[i], used = 0; memset(c, 0, sizeof c), flg = true;
            if (p != -1) c[p] = cp;
            for (int k = 0; k < 5; ++ k) if (k != i) {
                ll t = rem[k] - sum;
                if (t < 0) t = 1 - t >> 1; else t = 0;
                if ((c[k] += t) > w2[min(i, k)][max(i, k)]) {flg = false; break;}
                used += t;
            }
            if (flg && used <= sum) {
                sum -= used;
                for (int k = 0; k < 5 && sum; ++ k) if (i != k) {
                    ll t = min(sum, w2[min(i, k)][max(i, k)] - c[k]);
                    c[k] += t, sum -= t;
                }
                if (!sum) {
                    for (int j = 0; j < 5; ++ j) if (i != j) rw2[min(i, j)][max(i, j)] = c[j];
                    return true;
                }
            }
        }
        for (int a = 0; a < 5; ++ a)
        for (int b = a + 1; b < 5; ++ b)
        for (int c = b + 1; c < 5; ++ c) {
            memset(rw1, 0, sizeof rw1), memset(rw2, 0, sizeof rw2);
            for (int j = 0; j < 5; ++ j) rem[j] = mid - used[j];
            ll lim = INF;
            for (int i = 0; i < 5; ++ i) if (i != a && i != b && i != c) lim = min(lim, rem[i]);
            ll x = min(lim, w2[a][b]), y = 0, z = 0;
            if (lim < 0) continue;
            ll va = -rem[a], vb = -rem[b], vc = -rem[c];
            y = min(lim - x, max(0ll, va - x));
            if (y > w2[a][c] || x + y < va) continue;
            if (x - y < vb) z = vb - x + y;
            if (x + y - z < va || z > w2[b][c] || x + y + z > lim) continue;
            y += min(lim - x - y - z, min(w2[a][c] - y, x + z - y - vb));
            z += min(lim - x - y - z, min(w2[b][c] - z, x + y - z - va));
            ll xy = max(0ll, min(x, min(w2[a][c] - y, x + z - y - vb >> 1)));
            x -= xy, y += xy;
            ll xz = max(0ll, min(x, min(w2[b][c] - z, x + y - z - va >> 1)));
            x -= xz, z += xz;
            y += min(lim - x - y - z, min(w2[a][c] - y, x + z - y - vb));
            z += min(lim - x - y - z, min(w2[b][c] - z, x + y - z - va));
            x -= min(x, min(x + y - z - va, x + z - y - vb));
            rw2[a][b] = x, rw2[a][c] = y, rw2[b][c] = z;
            if (y + z - x >= vc) return true;
        }
        return false;
    }

    ll main() {
        // scanf("%d%d", &n, &k);
        n = ::N, k = ::K;
        for (int i = 0; i < k; ++ i)
            for (int j = 1; j <= n; ++ j) {
                // scanf("%d", &s[j][i].v);
                s[j][i].v = ::a[i][j];
                s[j][i].id = i;
            }
        for (int i = 1; i <= n; ++ i) {
            for (int j = k; j < 5; ++ j) s[i][j].v = s[i][k - 1].v, s[i][j].id = j;
            std::sort(s[i], s[i] + 5);
        }
        for (int i = 1; i <= n; ++ i) {
            ans[i] = s[i][2].v;
            for (int j = 0; j < 5; ++ j) used[s[i][j].id] += abs(ans[i] - s[i][j].v);
            w1[s[i][0].id] += s[i][1].v - s[i][0].v;
            w1[s[i][4].id] += s[i][4].v - s[i][3].v;
            add(s[i][0].id, s[i][1].id, s[i][2].v - s[i][1].v);
            add(s[i][3].id, s[i][4].id, s[i][3].v - s[i][2].v);
        }
        ll l = 0, r = 1e15;
        while (l < r) {ll mid = l + r >> 1; check(mid) ? r = mid : l = mid + 1;}
        return l;
        // check(l);
        // for (int i = 1; i <= n; ++ i) {
        //     int a = s[i][0].id, b = s[i][1].id; if (a > b) swap(a, b);
        //     if (rw2[a][b] || rw1[s[i][0].id]) {
        //         ll t = min(rw2[a][b], 1ll * s[i][2].v - s[i][1].v);
        //         ans[i] -= t, rw2[a][b] -= t, a = s[i][0].id;
        //         if (rw1[a]) t = min(rw1[a], 1ll * s[i][1].v - s[i][0].v), ans[i] -= t, rw1[a] -= t;
        //     } else {
        //         a = s[i][3].id, b = s[i][4].id;
        //         if (a > b) swap(a, b);
        //         ll t = min(rw2[a][b], 1ll * s[i][3].v - s[i][2].v);
        //         ans[i] += t, rw2[a][b] -= t, a = s[i][4].id;
        //         if (rw1[a]) t = min(rw1[a], 1ll * s[i][4].v - s[i][3].v), ans[i] += t, rw1[a] -= t;
        //     }
        // }
        // for (int i = 1; i <= n; ++ i) printf("%lld ", ans[i]);
        // return 0;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%lld", &b[i]) != 1) {
            quitf(0, "invalid output, read b[i]");
        }
        if (b[i] < INT_MIN || b[i] > INT_MAX) {
            quitf(0, "invalid output, b[i] out of range");
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    
    for (int k = 0; k < K; k ++) {
        long long res = 0;
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%lld", &a[k][i]);
            res += abs(a[k][i] - b[i]);
        }
        ans = max(ans, res);
    }
    Ans = std_by_zqs2020::main();
    if (ans != Ans) {
        quitf(0, "wrong answer, ans != Ans");
    }
    quitf(1, "ok");
    return 0;
}