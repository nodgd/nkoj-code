#include <stdio.h>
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

const int MAX_N = 200000 + 5;
const int Bs = 233;

int N, M, Key, Tap, LOG, A;
i64 last_ans;
int a[MAX_N], aId[MAX_N], arank[MAX_N];
int bro[MAX_N], son[MAX_N], b[MAX_N], b_total;
int pos[MAX_N][2], fath[MAX_N][19], depth[MAX_N];

bool cmp_by_a(int id1, int id2) {
    return a[id1] < a[id2];
}

void dfs(int u) {
    b[++ b_total] = u;
    pos[u][0] = b_total;
    depth[u] = depth[fath[u][0]] + 1;
    for (int j = 1; ; j ++) {
        fath[u][j] = fath[fath[u][j - 1]][j - 1];
        if (fath[u][j] == 0) {
            LOG = LOG < j - 1 ? j - 1 : LOG;
            break;
        } 
    }
    for (int v = son[u]; v; v = bro[v]) {
        fath[v][0] = u;
        dfs(v);
    }
    b[++ b_total] = u;
    pos[u][1] = b_total;
}

int get_lca(int u, int v) {
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    for (int j = LOG; j >= 0; j --) {
        if (depth[fath[u][j]] >= depth[v]) {
            u = fath[u][j];
        }
    }
    if (u == v) {
        return u;
    }
    for (int j = LOG; j >= 0; j --) {
        if (fath[u][j] != fath[v][j]) {
            u = fath[u][j];
            v = fath[v][j];
        }
    }
    return fath[u][0];
}

struct Query {
    int u, v, lca;
    int l, r, bl;
    
    void init(int x, int y) {
        if (pos[x][0] > pos[y][0]) {
            swap(x, y);
        }
        u = x;
        v = y;
        lca = get_lca(x, y);
        if (lca == u) {
            l = pos[u][0];
            r = pos[v][0];
        } else {
            l = pos[u][1];
            r = pos[v][0];
        }
        bl = (l - 1) / Bs;
    }
};

int qk[MAX_N];
int Q;
Query q[MAX_N];

bool cmp_by_bl(const Query &x, const Query &y) {
    if (x.bl != y.bl) {
        return x.bl < y.bl;
    } else {
        return x.bl & 1 ^ x.r < y.r;
    }
}

struct DataStructure {
    int l, r;
    i64 ans;
    bool have[MAX_N];
    int c[MAX_N];
    i64 d[MAX_N];
    
    DataStructure() {
        l = 1;
    }
    
    void push_pop(int u) {
        int x = a[u];
        int p = arank[u];
        int cnt = 1;
        int w = have[u] ? -1 : 1;
        for (int j = p + 1; j <= N; j += j & -j) {
            cnt += c[j];
        }
        ans += 1ll * w * x * cnt;
        for (int j = p; j >= 1; j -= j & -j) {
            c[j] += w;
        }
        for (int j = p - 1; j >= 1; j -= j & -j) {
            ans += w * d[j];
        }
        w *= x;
        for (int j = p; j <= N; j += j & -j) {
            d[j] += w;
        }
        have[u] ^= 1;
    }
    
    void move_to(int ql, int qr) {
        while (r < qr) {
            push_pop(b[++ r]);
        }
        while (l > ql) {
            push_pop(b[-- l]);
        }
        while (l < ql) {
            push_pop(b[l ++]);
        }
        while (r > qr) {
            push_pop(b[r --]);
        }
    }
};

DataStructure ds;

int main() {
    N = read_int();
    M = read_int();
    Key = read_int() % N;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = A < a[i] ? a[i] : A;
        aId[i] = i;
    }
    sort(aId + 1, aId + 1 + N, cmp_by_a);
    for (int i = 1; i <= N; i ++) arank[aId[i]] = i;
    for (int i = 1; i <= N; i ++) {
        int fa = read_int();
        if (fa) {
            bro[i] = son[fa];
            son[fa] = i;
        }
    }
    dfs(1);
    Tap = 1;
    for (int i = 1; i <= M; i ++) {
        char op = read_char();
        while (op < 'A') {
            op = read_char();
        }
        if (op == 'C') {
            Tap = read_int();
            qk[i] = -Tap;
        } else {
            int k = read_int();
            if (A == 1) {
                k = (k + (last_ans & 1) * Key) % N + 1;
                int lca = get_lca(k, Tap);
                int cnt = depth[k] + depth[Tap] - depth[lca] * 2 + 1;
                last_ans = cnt * (cnt + 1ll) >> 1;
                printf("%lld\n", last_ans);
            }
            qk[i] = k;
            q[++ Q].init(Tap, k % N + 1);
            if (Key) {
                q[++ Q].init(Tap, (k + Key) % N + 1);
            }
        }
    }
    if (A == 1) {
        return 0;
    }
    sort(q + 1, q + 1 + Q, cmp_by_bl);
    map<pair<int, int>, i64> ans;
    for (int i = 1; i <= Q; i ++) {
        ds.move_to(q[i].l, q[i].r);
        if (q[i].lca != q[i].u) {
            ds.push_pop(q[i].lca);
        }
        ans[make_pair(q[i].u, q[i].v)] = ds.ans;
        ans[make_pair(q[i].v, q[i].u)] = ds.ans;
        if (q[i].lca != q[i].u) {
            ds.push_pop(q[i].lca);
        }
    }
    last_ans = 0;
    Tap = 1;
    for (int i = 1; i <= M; i ++) {
        if (qk[i] < 0) {
            Tap = -qk[i];
        } else {
            int k = (qk[i] + (last_ans & 1) * Key) % N + 1;
            last_ans = ans[make_pair(Tap, k)];
            printf("%lld\n", last_ans);
        }
    }
    return 0;    
}