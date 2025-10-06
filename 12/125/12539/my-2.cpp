// 暴力：枚举根节点，线段树合并。
// 线段树合并时保留原始版本，为换根做准备
// O(n^2 \log n)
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

const int MAX_N = 100000 + 5;
const int MAX_SEG = 4000000 + 5;
const int P = 998244353;

int add(int a, int b) {
    return a + b < P ? a + b : a + b - P;
}

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int val[MAX_N], id[MAX_N], rk[MAX_N];
int seg[MAX_N], total, ans;
struct SegmentNode {
    int ls, rs, sum, lzy;
    void clear() {
        ls = 0, rs = 0;
        sum = 0, lzy = 1;
    }
    void mul(int v) {
        sum = 1ll * sum * v % P;
        lzy = 1ll * lzy * v % P;
    }
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i) {
    node[i].sum = add(node[node[i].ls].sum, node[node[i].rs].sum);
}
void segment_insert(int &i, int l, int r, int ip, int iv) {
    if (!i) node[i = ++ total].clear();
    node[i].sum = iv;
    if (l == r) return;
    if (ip <= mid) segment_insert(node[i].ls, l, mid, ip, iv);
    else segment_insert(node[i].rs, mid + 1, r, ip, iv);
}
int segment_merge(int i, int j, int l, int r, int sli, int slj, int lzi, int lzj) {
    if (!i && !j) return 0;
    int k = ++ total;
    node[k].clear();
    if (!j) {
        node[k] = node[i];
        node[k].mul(1ll * slj * lzi % P);
        // printf("    merge: [%d,%d] if2  slj=%d,lzi=%d -> sum=%d\n", l, r, slj, lzi, node[k].sum);
    } else if (!i) {
        node[k] = node[j];
        node[k].mul(1ll * sli * lzj % P);
        // printf("    merge: [%d,%d] if3  sli=%d,lzj=%d -> sum=%d\n", l, r, sli, lzj, node[k].sum);
    } else {
        // assert(l < r);
        // printf("    merge: [%d,%d] if4\n", l, r);
        lzi = 1ll * lzi * node[i].lzy % P;
        lzj = 1ll * lzj * node[j].lzy % P;
        int sri = (sli + 1ll * lzi * node[node[i].ls].sum) % P;
        int srj = (slj + 1ll * lzj * node[node[j].ls].sum) % P;
        // printf("        sl=%d,%d, sr=%d,%d, lz=%d,%d,%d,%d\n", sli, slj, sri, srj, lzi, lzj, node[i].lzy, node[j].lzy);
        node[k].ls = segment_merge(node[i].ls, node[j].ls, l, mid, sli, slj, lzi, lzj);
        node[k].rs = segment_merge(node[i].rs, node[j].rs, mid + 1, r, sri, srj, lzi, lzj);
        segment_update(k);
        // printf("    merge: [l=%d,r=%d] sum=%d\n", l, r, node[k].sum);

    }
    return k;
}
void segment_print(int i, int l, int r, int lzy) {
    if (!i) return;
    if (l == r) {
        int f = 1ll * lzy * node[i].sum % P;
        printf("f[%d]=%d ", l, f);
        return;
    }
    lzy = 1ll * lzy * node[i].lzy % P;
    segment_print(node[i].ls, l, mid, lzy);
    segment_print(node[i].rs, mid + 1, r, lzy);
}
void segment_calcul(int i, int l, int r, int lzy) {
    if (!i) return;
    if (l == r) {
        ans = (ans + 1ll * lzy * node[i].sum % P * val[id[l]]) % P;
        return;
    }
    lzy = 1ll * lzy * node[i].lzy % P;
    segment_calcul(node[i].ls, l, mid, lzy);
    segment_calcul(node[i].rs, mid + 1, r, lzy);
}

void dfs(int u, int fa) {
    // printf("dfs: u=%d, rk=%d\n", u, rk[u]);
    seg[u] = 0;
    segment_insert(seg[u], 1, N, rk[u], 1);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u);
            seg[u] = segment_merge(seg[u], seg[v], 1, N, 0, 1, 1, 1);
            // printf("  dfs: u=%d,v=%d seg=%d: ", u, v, seg[u]);
            // segment_print(seg[u], 1, N, 1);
            // printf("\n");
        }
    }
    // printf("dfs: u=%d, seg=%d: ", u, seg[u]);
    // segment_print(seg[u], 1, N, 1);
    // printf("\n");
}

int main() {
    N = read_int();
    for (int i = 2, j = 2; i <= N; i ++) {
        int x = i, y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int(), id[i] = i;
    }
    sort(id + 1, id + 1 + N, [] (int i, int j) {
        return val[i] < val[j] || val[i] == val[j] && i < j;
    });
    for (int i = 1; i <= N; i ++) {
        rk[id[i]] = i;
    }
    
    for (int i = 1; i <= N; i ++) {
        total = 0, ans = 0;
        dfs(i, 0);
        segment_calcul(seg[i], 1, N, 1);
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}