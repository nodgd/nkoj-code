#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 300000 + 5;

int N, M;
int fath[MAX_N], a[MAX_N];  //父亲、运算符号
int son[MAX_N], bro[MAX_N], depth[MAX_N];   //左儿子右兄弟、节点深度
i64 h[MAX_N], v[MAX_N];     //防御值、运算的数
int root[MAX_N], ans1[MAX_N], ans2[MAX_N];  //左偏树的根节点、城市的答案、骑士的答案

struct LeftistNode {    //左偏树节点编号=骑士编号
    i64 val, lzm, lza;  //标记定义：先乘再加，val = val * lzm + lza;
    int dis, ls, rs;
} node[MAX_N];

inline void pushdown(int i) {
    i64 lzm = node[i].lzm;
    i64 lza = node[i].lza;
    node[i].lzm = 1;
    node[i].lza = 0;
    int j;
    if (j = node[i].ls) {
        node[j].val = node[j].val * lzm + lza;
        node[j].lzm *= lzm;
        node[j].lza = node[j].lza * lzm + lza;
    }
    if (j = node[i].rs) {
        node[j].val = node[j].val * lzm + lza;
        node[j].lzm *= lzm;
        node[j].lza = node[j].lza * lzm + lza;
    }
}
int merge(int i, int j) {
    if (!i || !j) {
        return i + j;
    }
    if (node[i].val > node[j].val) {
        swap(i, j);
    }
    pushdown(i);
    node[i].rs = merge(node[i].rs, j);
    if (node[node[i].ls].dis < node[node[i].rs].dis) {
        swap(node[i].ls, node[i].rs);
    }
    node[i].dis = node[node[i].rs].dis + 1;
    return i;
}

void dfs_solve(int u) {
    //先递归儿子，并且合并到自己的左偏树中
    for (int v = son[u]; v; v = bro[v]) {
        dfs_solve(v);
        root[u] = merge(root[u], root[v]);
    }
    //如果根节点会死，先统计答案，然后删掉
    int i;
    while ((i = root[u]) && node[i].val < h[u]) {
        ans2[i] -= depth[u];
        ans1[u] ++;
        pushdown(i);
        root[u] = merge(node[i].ls, node[i].rs);
    }
    //战斗力发生变化，根节点的lazy和val都要改
    i = root[u];
    if (a[u] == 0) {
        node[i].val += v[u];
        node[i].lza += v[u];
    } else {
        node[i].val *= v[u];
        node[i].lzm *= v[u];
        node[i].lza *= v[u];
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &h[i]);
    }
    depth[1] = 1;
    for (int i = 2; i <= N; i ++) {
        scanf("%d%d%lld", &fath[i], &a[i], &v[i]);
        bro[i] = son[fath[i]];
        son[fath[i]] = i;
        depth[i] = depth[fath[i]] + 1;
    }
    for (int i = 1, c; i <= M; i ++) {
        scanf("%lld%d", &node[i].val, &c);
        ans2[i] = depth[c]; //答案初值为起点城市的深度，死掉时减去终点深度
        node[i].lzm = 1;
        node[i].dis = 1;
        root[c] = merge(root[c], i);
    }
    dfs_solve(1);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans1[i]);
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d\n", ans2[i]);
    }
    return 0;
}