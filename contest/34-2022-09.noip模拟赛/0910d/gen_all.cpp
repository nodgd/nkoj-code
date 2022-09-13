#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x0910d);
int pid;
char fn[100];
FILE *fout;

typedef long long i64;
const int MAX_N = 300000 + 5;

int N, Q, X, p[MAX_N];
pair<int,int> e[MAX_N];
struct Operate {
    int op, u, v, x;
    i64 y;
} opt[MAX_N];

int trs[MAX_N], trb[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
int dfn[MAX_N][2], dfn_, mc[MAX_N];// 计算修改次数的树状数组

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, dep[u] = dep[fa] + 1, siz[u] = 1;
    son[u] = 0, dfn[u][0] = ++ dfn_;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_tcp_1(v, u);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
    dfn[u][1] = dfn_;
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}

/* 复制my-1.cpp的代码 */
const int MAX_SEG = MAX_N * 80;
const i64 INF64 = 1e18;

vector<pair<int,int>> mdf[MAX_N];
vector<int> qry[MAX_N];
int root[MAX_N], total;
struct SegmentNode {
    i64 max, min, lazy;
    int ls, rs;
    void modify(int v) {
        max += v, min += v, lazy += v;
    }
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i) {
    node[i].max = max(node[node[i].ls].max, node[node[i].rs].max) + node[i].lazy;
    node[i].min = min(node[node[i].ls].min, node[node[i].rs].min) + node[i].lazy;
}
// 将[ml, Q]全都加上mv
void segment_modify(int &i, int l, int r, int ml, int mv) {
    if (!i) node[i = ++ total] = node[MAX_SEG - 1];
    if (ml <= l) {
        return node[i].modify(mv);
    }
    if (ml <= mid) {
        segment_modify(node[i].ls, l, mid, ml, mv);
    }
    segment_modify(node[i].rs, mid + 1, r, ml, mv);
    segment_update(i);
}
// 两棵线段树对应位置相加
void segment_merge(int &i, int j, int l, int r) {
    if (!i || !j) {
        i |= j;
    } else if (l == r) {
        node[i].modify(node[j].lazy);
    } else {
        node[i].lazy += node[j].lazy;
        segment_merge(node[i].ls, node[j].ls, l, mid);
        segment_merge(node[i].rs, node[j].rs, mid + 1, r);
        segment_update(i);
    }
}
// 查询pos处的值
i64 segment_query_value(int i, int l, int r, int pos) {
    i64 tmp = node[i].lazy;
    if (!i || l == r) {
        return tmp;
    }
    if (pos <= mid) {
        tmp += segment_query_value(node[i].ls, l, mid, pos);
    } else {
        tmp += segment_query_value(node[i].rs, mid + 1, r, pos);
    }
    return tmp;
}
// 查询[ql, qr]范围内的最大值
i64 segment_query_max(int i, int l, int r, int ql, int qr) {
    i64 t0 = -INF64, t1 = -INF64;
    if (!i || ql <= l && r <= qr) {
        return node[i].max;
    }
    if (ql <= mid) {
        t0 = segment_query_max(node[i].ls, l, mid, ql, qr);
    }
    if (mid < qr) {
        t1 = segment_query_max(node[i].rs, mid + 1, r, ql, qr);
    }
    return max(t0, t1) + node[i].lazy;
}
// 查询[ql, qr]范围内的最小值
i64 segment_query_min(int i, int l, int r, int ql, int qr) {
    i64 t0 = INF64, t1 = INF64;
    if (!i || ql <= l && r <= qr) {
        return node[i].min;
    }
    if (ql <= mid) {
        t0 = segment_query_min(node[i].ls, l, mid, ql, qr);
    }
    if (mid < qr) {
        t1 = segment_query_min(node[i].rs, mid + 1, r, ql, qr);
    }
    return min(t0, t1) + node[i].lazy;
}
// 查询[1, qr]范围内，最右边一个<= qv的位置和值
pair<int,i64> segment_query_left(int i, int l, int r, int qr, i64 qv) {
    auto tmp = make_pair(-1, 0ll);
    if (node[i].min > qv) {
        return tmp;
    }
    if (l == r) {
        return make_pair(l, node[i].min);
    }
    if (mid < qr) {
        tmp = segment_query_left(node[i].rs, mid + 1, r, qr, qv - node[i].lazy);
    }
    if (tmp.first == -1) {
        tmp = segment_query_left(node[i].ls, l, mid, qr, qv - node[i].lazy);
    }
    tmp.second += node[i].lazy;
    return tmp;
}
#undef mid
/* 复制完了 */

void gen_one_query(int u, int qt) {
    i64 base_max = segment_query_value(root[u], 0, Q, qt);
    i64 base_min = segment_query_min(root[u], 0, Q, 0, qt);
    i64 base = base_max + base_min >> 1;
    int tmp = Rand() % 100;
    if (tmp < 10) {
        base = base_min;    // 答案为inf区间
    } else if (tmp < 15) {
        base = base_max;    // 查0，答案0
    } else {
        i64 b1 = Rand() % (base_max - base_min + 1) + base_min;
        i64 b2 = Rand() % (base_max - base_min + 1) + base_min;
        i64 b3 = Rand() % (base_max - base_min + 1) + base_min;
        base = max(max(b1, b2), b3);
        auto a = segment_query_left(root[u], 0, Q, qt, base);
        if (tmp < 80) {
            base = a.second; // 答案为[r_max - base, max(r_max, l_max) - base]
        } else {
            base = base; // 答案为r_max - base单个数值
        }
    }
    opt[qt].y = base_max - base;
}
void dfs_gen_query(int u) {
    for (int v = trs[u]; v; v = trb[v]) dfs_gen_query(v);
    for (int v = trs[u]; v; v = trb[v]) segment_merge(root[u], root[v], 0, Q);
    for (auto &t: mdf[u]) segment_modify(root[u], 0, Q, t.first, t.second);
    for (int t: qry[u]) gen_one_query(u, t);
}

void gen(int N_, int Q_, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    fout = fopen(fn, "w");
    fprintf(stderr, "pid=%d N=%d, Q=%d, Ty=%s\n", pid, N, Q, Ty.c_str());
    
    // 预备
    N = N_, Q = Q_;
    X = Ty == "x=1" ? 1 : 1e9;
    if (N == Q && pid % 3 == 0) {
        (pid / 3 & 1 ? N : Q) -= Rand() % (N / 100) + 1;
    }
    for (int i = 1; i <= N; i ++) {
        int j = Rand() % i + 1;
        if (Ty == "line") j = i;
        p[i] = p[j], p[j] = i;
    }
    
    // 生成一棵树，建立树剖
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.2) j = i - 1;
        if (i > N * 0.5) j = i - N * 0.3;
        if (i > N * 0.8) j = i - 1 - Rand() % 10;
        if (Ty == "line") j = i - 1;
        trb[i] = trs[j], trs[j] = i;
        e[i - 1] = make_pair(i, j);
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);

    // 生成修改操作
    int op3 = Ty == "5%" ? 5 : Ty == "95%" ? 95 : 50;
    for (int i = 1; i <= Q; i ++) {
        auto &o = opt[i];
        if (Rand() % 100 < op3) {
            o.op = 3;
        } else {
            o.op = Rand() % 2 + 1;
            o.u = Rand() % N + 1;
            o.v = Rand() % N + 1;
            if (Ty == "a=b") o.v = o.u;
            o.x = Rand() % (X + 1);
            if (Ty == "x=1") o.x = 1;
        }
    }
    auto bit__add = [] (int i, int v) {
        for (; i <= N; i += i & -i) {
            mc[i] += v;
        }
    };
    auto bit__sum = [] (int l, int r) {
        int s = 0;
        for (int i = r; i >= 1; i -= i & -i) {
            s += mc[i];
        }
        for (int i = l - 1; i >= 1; i -= i & -i) {
            s -= mc[i];
        }
        return s;
    };
    for (int i = 1; i <= Q; i ++) {
        auto &o = opt[i];
        if (o.op == 1 || o.op == 2) {
            int u = o.u, v = o.v;
            int x = o.op == 1 ? o.x : -o.x;
            if (dep[u] > dep[v]) swap(u, v);
            int p = get_lca(u, v);
            if (p != u) {
                mdf[u].push_back(make_pair(i, x));
                mdf[p].push_back(make_pair(i, -x));
            }
            mdf[v].push_back(make_pair(i, x));
            mdf[fath[p]].push_back(make_pair(i, -x));

            bit__add(dfn[u][0], 1);
            bit__add(dfn[v][0], 1);
            bit__add(dfn[p][0], -1);
            if (fath[p]) bit__add(dfn[fath[p]][0], -1);

        } else {
            int m = 0;
            for (int j = 1; j <= 200; j ++) {
                o.u = Rand() % N + 1;
                m += bit__sum(dfn[o.u][0], dfn[o.u][1]);
                if (m >= 2) break;
            }
            qry[o.u].push_back(i);
        }
    }

    // 在线段树合并的过程中，生成查询操作
    dfs_gen_query(1);

    // 输出到文件
    fprintf(fout, "%d %d\n", N, Q);
    shuffle(e + 1, e + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first;
        int y = e[i].second;
        if (Rand() % 2) swap(x, y);
        fprintf(fout, "%d %d\n", x, y);
    }
    for (int i = 1; i <= Q; i ++) {
        auto &o = opt[i];
        if (o.op == 1 || o.op == 2) {
            fprintf(fout, "%d %d %d %d\n", o.op, o.u, o.v, o.x);
        } else {
            fprintf(fout, "%d %d %lld\n", o.op, o.u, o.y);
        }
    }
    fclose(fout);

    // 清空
    for (int i = 1; i <= N; i ++) {
        trs[i] = trb[i] = 0;
        mdf[i].clear();
        qry[i].clear();
        root[i] = 0;
        mc[i] = 0;
    }
    total = dfn_ = 0;
}

int main() {
    gen(10, 10);
    gen(100, 100);
    gen(1000, 1000);
    gen(1000, 1000);

    gen(1, 100000, "a=b");
    gen(1, 100000, "a=b");
    gen(100000, 100000, "a=b");
    gen(100000, 100000, "a=b");

    gen(100000, 100000, "x=1");
    gen(100000, 100000, "x=1");
    gen(100000, 100000, "x=1");
    
    gen(30000, 30000, "line");
    gen(30000, 30000, "line");
    gen(100000, 100000, "line");

    gen(30000, 30000);
    gen(30000, 30000);
    gen(100000, 100000);

    gen(300000, 300000, "5%");
    gen(300000, 300000, "95%");
    gen(300000, 300000);

    for (int i = 1; i <= pid; i ++) {
        sprintf(fn, "my-2.exe < data/%d.in > data/%d.ans", i, i);
        system(fn);
    }
    return 0;
}