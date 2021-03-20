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

int N;
long long ans;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int siz[MAX_N], dfn[MAX_N], dfn_, id[MAX_N];

namespace Array01 {
    long long sum, cnt, cnt_ = 1e5;
    set<int> arr;
    // void print() {
    //     printf("{sum=%lld, ", sum);
    //     for (int x: arr) printf("(%d,%d)", x >> 1, x & 1);
    //     printf("}\n");
    //     fflush(stdout);
    // }
    void init() {
        arr.insert(1 << 1 | 0);
        arr.insert(N + 1 << 1 | 0);
        sum = N * (N + 1ll) >> 1;
    }
    void split(int x) {
        int yy = *-- arr.upper_bound(x << 1 | 1), y = yy >> 1;
        if (y == x) return;
        int zz = *arr.upper_bound(x << 1 | 1), z = zz >> 1;
        sum -= (z - y) * (z - y + 1ll) >> 1;
        sum += (x - y) * (x - y + 1ll) >> 1;
        sum += (z - x) * (z - x + 1ll) >> 1;
        arr.insert(x << 1 | yy & 1);
    }
    void merge(int x) {
        int xx = *arr.lower_bound(x << 1 | 0);
        int yy = *-- arr.lower_bound(x << 1 | 0), y = yy >> 1;
        if ((yy & 1) != (xx & 1)) return;
        int zz = *arr.upper_bound(x << 1 | 1), z = zz >> 1;
        sum -= (x - y) * (x - y + 1ll) >> 1;
        sum -= (z - x) * (z - x + 1ll) >> 1;
        sum += (z - y) * (z - y + 1ll) >> 1;
        arr.erase(xx);
    }
    void modify(int x, int v) {
        // printf("    modify:x=%d,v=%d\n", x, v);
        if (x > 1) split(x);
        if (x < N) split(x + 1);
        arr.erase(arr.lower_bound(x << 1 | 0));
        arr.insert(x << 1 | v);
        if (x > 1) merge(x);
        if (x < N) merge(x + 1);
    }
}

void dfs_tcp_1(int u, int fa) {
    siz[u] = 1, id[dfn[u] = ++ dfn_] = u;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
        }
    }
}
void dfs_dsu(int u, int fa, int keep) {
    // printf("u=%d, fa=%d, keep=%d\n", u, fa, keep), Array01::print();
    int son = 0;
    for (int j = elast[u], v; v = ey[j], j; j = enext[j]) {
        if (v != fa && siz[son] < siz[v]) son = v;
    }
    for (int j = elast[u], v; v = ey[j], j; j = enext[j]) {
        if (v != fa && v != son) dfs_dsu(v, u, 0);
    }
    if (son) dfs_dsu(son, u, 1);
    for (int j = elast[u], v; v = ey[j], j; j = enext[j]) {
        if (v != fa && v != son) {
            for (int l = dfn[v], r = dfn[v] + siz[v] - 1, i = l; i <= r; i ++) {
                Array01::modify(id[i], 1);
            }
        }
    }
    Array01::modify(u, 1);
    // printf("u=%d::", u), Array01::print(), printf("\n");
    ans += (N * (N + 1ll) >> 1) - Array01::sum;
    if (keep) return;
    for (int l = dfn[u], r = dfn[u] + siz[u] - 1, i = l; i <= r; i ++) {
        Array01::modify(id[i], 0);
    }
    // printf("u=%d::", u), Array01::print(), printf("\n");
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    Array01::init();
    dfs_dsu(1, 0, 1);
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d cnt=%d\n", clock(), Array01::cnt);
    return 0;
}