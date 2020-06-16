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
const int MAX_SEG = 1 << 19 | 5;

/* 存树 */
int N, Q;
int w[MAX_N], elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];

/* 树林剖分 */
int fath[MAX_N], siz[MAX_N], depth[MAX_N];
int son[MAX_N], anc[MAX_N], btm[MAX_N];     //btm[u]: u所在重链的底部叶子节点
int dfn[MAX_N], dfn_, tid[MAX_N];           //tid[x]: DFS序编号为x的节点，dfn[tid[x]]==x

/* DP预处理初始矩阵 */
i64 f[MAX_N][2];        //普通DP        f0[u]: 以u为根的最大连通块(可以为空)    f1[u]: u子树的最大连通块
i64 mt_a[MAX_N];        //节点矩阵的a,c     mt_a[u] = w[u] + ∑F0[轻]   
struct PriorityQueue {
    priority_queue<i64> a, d;
    i64 top() {
        for (; d.size() && a.top() == d.top(); a.pop(), d.pop());
        return a.size() ? a.top() : 0;
    }
} mt_d[MAX_N];          //节点矩阵的d       .top() = max(F1[轻])     

/* 线段树套矩阵 */
struct SegmentNode {                // F0[u] = max(F0[重]+a, b)
    i64 a, b, c, d;                 // F1[u] = max(F1[重], F[重]+c, d)
} qres, node[MAX_SEG];
inline SegmentNode operator * (const SegmentNode &A, const SegmentNode &B) {
    SegmentNode C;
    C.a = A.a + B.a;
    C.b = max(A.a + B.b, A.b);
    C.c = max(A.c + B.a, B.c);
    C.d = max(max(A.d, B.d), A.c + B.b);
    return C;
}

void dfs_tcp_1(int u, int fa) {
    siz[u] = 1;
    fath[u] = fa;
    depth[u] = depth[fa] + 1;
    f[u][0] = w[u];
    f[u][1] = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
            f[u][0] += f[v][0];     //树链剖分第一次DFS，顺便普通DP
            f[u][1] = max(f[u][1], f[v][1]);
        }
    }
    f[u][0] = max(f[u][0], 0ll);
    f[u][1] = max(f[u][1], f[u][0]);
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u] = ++ dfn_;
    tid[dfn_] = u;
    btm[u] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
        btm[u] = btm[son[u]];
    }
    mt_a[u] = w[u];
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u] && v != son[u]) {
            mt_a[u] += f[v][0];
            mt_d[u].a.push(f[v][1]);   //树链剖分第二次DFS顺便预处理矩阵参数
            dfs_tcp_2(v, v);
        }
    }
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        int u = tid[l];
        node[i].a = mt_a[u];
        node[i].b = 0;
        node[i].c = mt_a[u];
        node[i].d = mt_d[u].top();
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] * node[i << 1 | 1];
    }
}
void segment_modify(int i, int l, int r, int pos) {
    if (l == r) {
        int u = tid[l];
        node[i].a = mt_a[u];
        node[i].b = 0;
        node[i].c = mt_a[u];
        node[i].d = mt_d[u].top();
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos);
    }
    node[i] = node[i << 1] * node[i << 1 | 1];
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres = qres * node[i];
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

void query(int u) { //查询u重链底端到自己的矩阵乘积，则F0=max(0+a, b); F1=max(0, 0+c, d);
    qres.a = qres.b = qres.c = qres.d = 0;
    segment_query(1, 1, N, dfn[u], dfn[btm[u]]);
}
void modify(int u, i64 x) {
    mt_a[u] += x - w[u];
    w[u] = x;
    while (u) {
        segment_modify(1, 1, N, dfn[u]);

        u = anc[u]; //如果重链顶端的F0,F1变化，则继续向上改
        query(u);
        i64 F0 = max(qres.a, qres.b);
        i64 F1 = max(qres.c, qres.d);   
        int v = fath[u];
        if (!v || f[u][0] == F0 && f[u][1] == F1) {
            break;
        }
        mt_a[v] = mt_a[v] - f[u][0] + F0;
        mt_d[v].d.push(f[u][1]);
        mt_d[v].a.push(F1);
        f[u][0] = F0;
        f[u][1] = F1;
        u = v;
    }
}
int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        w[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    segment_build(1, 1, N);
    while (Q --) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int u = read_int();
        if (op == 'M') {
            int x = read_int();
            modify(u, x);
        } else {
            query(u);
            printf("%lld\n", max(qres.c, qres.d));
        }
    }
    return 0;
}