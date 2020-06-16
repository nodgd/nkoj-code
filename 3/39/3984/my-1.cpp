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

typedef double f64;

const int MAX_N = 100000 + 5;

int N, L0, L1, Zmax;
int elast[MAX_N], vis[MAX_N], vis_, size[MAX_N], gc;
vector<int> gcs;
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
f64 dz, f[MAX_N], sumz[MAX_N];
int dis[MAX_N];
int fath[MAX_N], q[MAX_N], qhead, qtail;
int fl, dq[MAX_N], dqhead, dqtail, dql;

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    size[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            size[u] += size[v];
            ms = max(ms, size[v]);
        }
    }
    ms = max(ms, n - size[u]);
    gc = ms << 1 <= n ? u : gc;
}
void build_conq(int u, int n) {
    if (n < L0 + 1) {
        return;
    }
    dfs_find_gc(u, 0, n);
    vis[u = gc] = ++ vis_;
    gcs.push_back(u);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            build_conq(v, size[v] < size[u] ? size[v] : n - size[u]);
        }
    }
}

bool check() {
    f64 res = -1e20;
    for (int c: gcs) {
        vis_ = vis[c];
        fl = 0;
        for (int j = elast[c]; j; j = e[j].next) {
            int v = e[j].y;
            if (vis[v] > vis_) {
                q[0] = v;
                qhead = 0;
                qtail = 1;
                dis[v] = 1;
                sumz[v] = e[j].z - dz;
                fath[v] = c;
                while (qhead != qtail) {
                    int u = q[qhead ++];
                    if (dis[u] == L1) {
                        break;
                    }
                    for (int j = elast[u]; j; j = e[j].next) {
                        int v = e[j].y;
                        if (vis[v] > vis_ && v != fath[u]) {
                            dis[v] = dis[u] + 1;
                            sumz[v] = sumz[u] + e[j].z - dz;
                            fath[v] = u;
                            q[qtail ++] = v;
                        }
                    }
                }
                dqhead = 0;
                dqtail = 0;
                for (int i = 0, k = min(fl, L1 - 1); i < qhead; i ++) {
                    int v = q[i];
                    for (; k >= 0 && k >= L0 - dis[v]; k --) {
                        for (; dqhead != dqtail && f[dq[dqtail - 1]] < f[k]; dqtail --);
                        dq[dqtail ++] = k;
                    }
                    for (; dqhead != dqtail && dq[dqhead] > L1 - dis[v]; dqhead ++);
                    if (dqhead != dqtail) {
                        res = max(res, f[dq[dqhead]] + sumz[v]);
                        if (res >= 0) {
                            break;
                        }
                    }
                }
                for (int i = 0; i < qhead; i ++) {
                    int v = q[i];
                    f[dis[v]] = max(f[dis[v]], sumz[v]);
                }
                fl = max(fl, dis[q[qhead - 1]]);
            }
        }
        for (int i = 1; i <= fl; i ++) {
            f[i] = -1e20;
        }
        if (res >= 0) {
            return true;
        }
    }
    return false;
}

int main() {
    N = read_int();
    L0 = read_int();
    L1 = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        Zmax = max(Zmax, z);
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    build_conq(1, N);
    for (int i = 1; i <= N; i ++) {
        vis[i] = vis[i] ? vis[i] : ++ vis_;
    }
    for (int i = 1; i <= L1; i ++) {
        f[i] = -1e20;
    }
    f64 l = 1, r = Zmax;
    while (r - l > 1e-5) {
        dz = (l + r) * 0.5;
        if (check()) {
            l = dz;
        } else {
            r = dz;
        }
    }
    l = (l + r) * 0.5;
    printf("%.3lf\n", l);
    return 0;
}