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

int N, Q;
int A, a[MAX_N], av[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], son[MAX_N];
int dfn_, dfn[MAX_N][2], ver[MAX_N], val[MAX_N], dis[MAX_N];
int Bn, Bs, bi[MAX_N];
int qu[MAX_N], qv[MAX_N], qi[MAX_N], qans[MAX_N];

namespace Data {
    const int As = 512;
    int cnt[MAX_N], cmx[505];
    int cc_[MAX_N << 1], *ch = cc_, *ccnt[505];
    int u, v;

    void init() {
        for (int i = 1; i <= N; i ++) {
            cnt[a[i]] ++;
        }
        for (int i = 0; i * As <= A; i ++) {
            int l = i * As, r = l + As, s = 0;
            for (int j = l; j < r && j <= A; j ++) {
                s += cnt[j];
                cnt[j] = 0;
            }
            ccnt[i] = ch, ch += s + 1;
        }
    }
    int query() {
        int mx = -1, j = -1;
        for (int i = 0; i * As <= A; i ++) {
            if (mx < cmx[i]) {
                mx = cmx[i], j = i;
            }
        }
        int l = j * As, r = l + As;
        for (int i = l; i < r && i <= A; i ++) {
            if (mx == cnt[i]) {
                return i;
            }
        }
        return 0;
    }
    void push_one(int x) {
        int i = x / As;
        ccnt[i][cnt[x]] --;
        cnt[x] ++;
        ccnt[i][cnt[x]] ++;
        cmx[i] += cmx[i] < cnt[x];
    }
    void pop_one(int x) {
        int i = x / As;
        ccnt[i][cnt[x]] --;
        cmx[i] -= !ccnt[i][cmx[i]];
        cnt[x] --;
        ccnt[i][cnt[x]] ++;
    }
    void push_all(int l, int r) {
        for (int i = l; i <= r; i ++) {
            push_one(val[i]);
        }
    }
    void pop_all(int l, int r) {
        for (int i = l; i <= r; i ++) {
            pop_one(val[i]);
        }
    }
}

void dfs1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs1(v, u);
            siz[u] += siz[v];
            if (siz[son[u]] < siz[v]) {
                son[u] = v;
            }
        }
    }
}
void dfs2(int u) {
    dfn[u][0] = ++ dfn_;
    ver[dfn_] = u;
    val[dfn_] = a[u];
    if (son[u]) {
        dfs2(son[u]);
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs2(v);
        }
    }
    dfn[u][1] = dfn_;
}
bool in_subtree(int u, int v) {
    return dfn[u][0] <= dfn[v][0] && dfn[v][0] <= dfn[u][1];
}
void move(int &us, int ut) {
    if (!us) {
        Data::push_all(dfn[ut][0], dfn[ut][1]);
    } else if (in_subtree(us, ut)) {
        Data::pop_all(dfn[us][0], dfn[ut][0] - 1);
        Data::pop_all(dfn[ut][1] + 1, dfn[us][1]);
    } else if (in_subtree(ut, us)) {
        Data::push_all(dfn[ut][0], dfn[us][0] - 1);
        Data::push_all(dfn[us][1] + 1, dfn[ut][1]);
    } else {
        Data::pop_all(dfn[us][0], dfn[us][1]);
        Data::push_all(dfn[ut][0], dfn[ut][1]);
    }
    us = ut;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = max(A, av[i] = a[i]);
    }
    sort(av + 1, av + 1 + N);
    A = unique(av + 1, av + 1 + N) - av - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(av + 1, av + 1 + A, a[i]) - av;
    }
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs1(1, 0);
    dfs2(1);

    for (int i = 2; i <= N; i ++) {
        int x = ver[i - 1], y = ver[i];
        if (y == son[x]) {
            dis[i] += siz[x] - siz[y];
        } else {
            dis[i] += siz[x] + siz[y];
        }
        dis[i] += dis[i - 1];
    }
    Bs = sqrt(dis[N]) + 0.99;
    for (int i = 1, ir; i <= N; i = ir) {
        Bn ++, ir = i + 1;
        for (; ir <= N && dis[ir] - dis[i] <= Bs; ir ++) {
            bi[ir] = Bn;
        }
    }

    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        qu[i] = read_int(), qv[i] = read_int(), qi[i] = i;
        if (dfn[qu[i]][0] > dfn[qv[i]][0]) {
            swap(qu[i], qv[i]);
        }
    }
    sort(qi + 1, qi + 1 + Q, [] (int i, int j) {
        int ii = bi[dfn[qu[i]][0]], jj = bi[dfn[qu[j]][0]];
        if (ii != jj) {
            return ii < jj;
        } else if (ii & 1) {
            return dfn[qv[i]][0] < dfn[qv[j]][0];
        } else {
            return dfn[qv[i]][0] > dfn[qv[j]][0];
        }
    });

    Data::init();
    for (int i = 1; i <= Q; i ++) {
        int u = qu[qi[i]], v = qv[qi[i]];
        move(Data::u, u);
        move(Data::v, v);
        qans[qi[i]] = Data::query();
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", av[qans[i]]);
    }
    fprintf(stderr, "clock=%d Bs=%d,Bn=%d\n", clock(), Bs, Bn);
    return 0;
}