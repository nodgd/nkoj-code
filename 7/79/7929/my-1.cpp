#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_i64(i64 x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 200000 + 5;
const int MAX_SEG = MAX_N * 100;

int Ty, N, Q;
i64 last_ans;
int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N];
int anc[MAX_N], id[MAX_N], id_;
i64 spz[MAX_N], sgz[MAX_N];

i64 sperd[MAX_N], sperz[MAX_N];
int per[MAX_N], root[MAX_N], total_node;
struct SegmentNode {
    int ls, rs, lza;
    i64 sum;
} node[MAX_SEG];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            spz[v] = ez[j];
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    id[u] = ++ id_;
    sgz[id_] = sgz[id_ - 1] + spz[u];
    spz[u] += spz[fath[u]];
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
inline int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}

void segment_add(int &i, int l, int r, int ml, int mr) {
    node[++ total_node] = node[i];
    i = total_node;
    if (ml <= l && r <= mr) {
        node[i].sum += sgz[r] - sgz[l - 1];
        node[i].lza ++;
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_add(node[i].ls, l, mid, ml, mr);
    }
    if (mid + 1 <= mr) {
        segment_add(node[i].rs, mid + 1, r, ml, mr);
    }
    node[i].sum = node[node[i].ls].sum + node[node[i].rs].sum + node[i].lza * (sgz[r] - sgz[l - 1]);
}
i64 segment_query(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= l && r <= qr) {
        return node[i].sum;
    }
    int mid = l + r >> 1;
    i64 res = node[i].lza * (sgz[min(qr, r)] - sgz[max(ql, l) - 1]);
    if (ql <= mid) {
        res += segment_query(node[i].ls, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query(node[i].rs, mid + 1, r, ql, qr);
    }
    return res;
}

void tcp_modify(int u, int &rot) {
    for (; u; u = fath[anc[u]]) {
        segment_add(rot, 1, N, id[anc[u]], id[u]);
    }
}
i64 tcp_query(int u, int rot0, int rot1, int rot2, int rot3) {
    i64 res = 0;
    for (; u; u = fath[anc[u]]) {
        res += segment_query(rot0, 1, N, id[anc[u]], id[u]);
        res += segment_query(rot1, 1, N, id[anc[u]], id[u]);
        res -= segment_query(rot2, 1, N, id[anc[u]], id[u]);
        res -= segment_query(rot3, 1, N, id[anc[u]], id[u]);
    }
    return res;
}
void dfs_build(int u) {
    sperd[u] = sperd[fath[u]] + dep[per[u]];
    sperz[u] = sperz[fath[u]] + spz[per[u]];
    root[u] = root[fath[u]];
    tcp_modify(per[u], root[u]);
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u]) {
            dfs_build(v);
        }
    }
}

int main() {
    Ty = read_i64(), N = read_i64(), Q = read_i64();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_i64(), y = read_i64(), z = read_i64();
        ey[j] = y, ez[j] = z, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, ez[j] = z, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0), dfs_tcp_2(1, 1);
    for (int i = 1; i <= N; i ++) {
        per[i] = read_i64();
    }
    dfs_build(1);
    for (int i = 1; i <= Q; i ++) {
        last_ans *= Ty;
        int x = read_i64() ^ last_ans;
        int y = read_i64() ^ last_ans;
        int z = read_i64() ^ last_ans;
        int s = get_lca(x, y), t = fath[s];
        last_ans = (dep[x] + dep[y] - dep[s] - dep[t]) * spz[z];
        last_ans += sperz[x] + sperz[y] - sperz[s] - sperz[t];
        last_ans -= tcp_query(z, root[x], root[y], root[s], root[t]) * 2;
        write_i64(last_ans), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}