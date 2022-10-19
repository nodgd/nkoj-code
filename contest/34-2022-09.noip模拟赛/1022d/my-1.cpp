#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const int MAX_SEG = MAX_N * 22;

char s[MAX_N];
int N, fath[MAX_N], trs[MAX_N], trb[MAX_N];
int rg[MAX_N], bc[MAX_N], ans[MAX_N];
int root[MAX_N], total;
struct Matrix {
    int c, l, r, m;
    void init(int c_) { c = l = r = m = c_; }
    void modify() { l = r = m = 0; }
    Matrix operator * (const Matrix &b) const {
        return (Matrix) {c + b.c, l < c ? l : c + b.l, b.r < b.c ? b.r : b.c + r, max(max(m, b.m), r + b.l)};
    }
};
struct SegmentNode {
    Matrix mat;
    int ls, rs;
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i, int l, int r) {
    Matrix ls, rs;
    ls.init(mid - l + 1), rs.init(r - mid);
    if (node[i].ls) ls = node[node[i].ls].mat;
    if (node[i].rs) rs = node[node[i].rs].mat;
    node[i].mat = ls * rs;
}
void segment_modify(int &i, int l, int r, int pos) {
    if (!i) node[i = ++ total].mat.init(r - l + 1);
    if (l == r) return node[i].mat.modify();
    pos <= mid ?
    segment_modify(node[i].ls, l, mid, pos) :
    segment_modify(node[i].rs, mid + 1, r, pos);
    segment_update(i, l, r);
}
void segment_merge(int &i, int j, int l, int r) {
    if (!i || !j) return (void)(i |= j);
    if (l == r) return;
    segment_merge(node[i].ls, node[j].ls, l, mid);
    segment_merge(node[i].rs, node[j].rs, mid + 1, r);
    segment_update(i, l, r);
}
int segment_query(int i, int l, int r, int qf) {
    if (l == r || node[i].mat.m < qf) return r;
    int lfm = !node[i].ls ? mid - l + 1 : node[node[i].ls].mat.m;
    if (lfm >= qf) return segment_query(node[i].ls, l, mid, qf);
    int lfr = !node[i].ls ? mid - l + 1 : node[node[i].ls].mat.r;
    int rfl = !node[i].rs ? r - mid : node[node[i].rs].mat.l;
    if (lfr + rfl >= qf) return mid - lfr; 
    return segment_query(node[i].rs, mid + 1, r, qf);
}
#undef mid

void dfs_solve(int u) {
    for (int v = trs[u]; v; v = trb[v]) dfs_solve(v);
    for (int v = trs[u]; v; v = trb[v]) segment_merge(root[u], root[v], 1, N);
    if (u) segment_modify(root[u], 1, N, u);
    if (u) rg[u] = segment_query(root[u], 1, N, u);
}
void dfs_update(int u) {
    if (u) for (int i = rg[u]; i >= 1; i -= i & -i) bc[i] ++;
    if (u) for (int i = u; i <= N; i += i & -i) ans[u] += bc[i];
    for (int v = trs[u]; v; v = trb[v]) dfs_update(v);
    if (u) for (int i = rg[u]; i >= 1; i -= i & -i) bc[i] --;
}

int main() {
    scanf("%s", s + 1);
    N = strlen(s + 1), trs[0] = 1;
    for (int i = 2, j = 0; i <= N; i ++) {
        for (; j && s[i] != s[j + 1]; j = fath[j]);
        fath[i] = j += s[i] == s[j + 1];
        trb[i] = trs[j], trs[j] = i;
    }
    dfs_solve(0), dfs_update(0);
    for (int i = 1; i <= N; i ++) printf("%d\n", ans[i]);
    fprintf(stderr, "clock=%d\n", (int)clock());
    return 0;
}