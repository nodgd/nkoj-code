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
inline void write_int(int x) {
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

const int MAX_N = 800000 + 5;
const int MAX_SEG = 40000000 + 5;

int N, Q;
int en[MAX_N], ei[MAX_N];
vector<int> e[MAX_N];
int A, a[MAX_N << 1], al[MAX_N], ar[MAX_N];
int T, vis[MAX_N], ver[MAX_N], root[MAX_N], tot;
i64 sumf[MAX_N];
struct SegmentNode {
    int ls, rs, cnt;
} node[MAX_SEG];

void vec_rotate(vector<int> &a, int k) {
    int n = a.size();
    vector<int> b;
    for (int i = k; i < n; i ++) b.push_back(a[i]);
    for (int i = 0; i < k; i ++) b.push_back(a[i]);
    a.swap(b);
}
void dfs(int u, int fa) {
    if (u == 1) {
        vec_rotate(e[u], 1);
        ei[u] = 0;
    } else {
        int i = find(e[u].begin(), e[u].end(), fa) - e[u].begin();
        vec_rotate(e[u], i + 1);
        ei[u] = ei[u] == i ? 0 : en[u] - i;
        e[u].pop_back(), en[u] --;
    }
    a[++ A] = u, al[u] = A;
    T = max(T, vis[u]);
    for (int i = 0; i < en[u]; i ++) {
        int v = e[u][i];
        vis[v] = vis[u] + (i < ei[u]);
        dfs(v, u);
        a[++ A] = u;
    }
    ar[u] = A;
}
void segment_modify(int &i, int l, int r, int pos) {
    node[++ tot] = node[i], node[i = tot].cnt ++;
    if (l == r) return;
    pos <= l + r >> 1 ? 
    segment_modify(node[i].ls, l, l + r >> 1, pos) :
    segment_modify(node[i].rs, l + r + 2 >> 1, r, pos);
}
int segment_query(int i, int l, int r, int k) {
    if (l == r) return a[l];
    return k <= node[node[i].ls].cnt ?
    segment_query(node[i].ls, l, l + r >> 1, k) :
    segment_query(node[i].rs, l + r + 2 >> 1, r, k - node[node[i].ls].cnt);
}

int main() {
    N = read_i64(), Q = read_i64();
    for (int i = 1; i <= N; i ++) {
        for (int j = 0, n = en[i] = read_i64(); j < n; j ++) {
            e[i].push_back(read_i64());
        }
    }
    vis[1] = 1, dfs(1, 0);
    for (int i = 1; i <= N; i ++) ver[i] = i;
    sort(ver + 1, ver + 1 + N, [&] (int i, int j) { return vis[i] < vis[j]; });
    for (int t = 1, k = 1; t <= T; t ++) {
        root[t] = root[t - 1];
        for (; k <= N && vis[ver[k]] == t - 1; k ++) {
            for (int u = ver[k], i = 0; i < ei[u]; i ++) {
                segment_modify(root[t], 1, A, ar[e[u][i]] + 1);
            }
        }
        for (int kk = k; kk <= N && vis[ver[kk]] == t; kk ++) {
            for (int u = ver[kk], i = ei[u]; i < en[u]; i ++) {
                segment_modify(root[t], 1, A, ar[e[u][i]] + 1);
            }
            segment_modify(root[t], 1, A, al[ver[kk]]);
        }
        sumf[t] = sumf[t - 1] + node[root[t]].cnt - 1;
    }
    for (int i = 1; i <= Q; i ++) {
        long long K = read_i64();
        if (K > sumf[T - 1]) K = sumf[T - 1] + (K - sumf[T - 1]) % (A - 1);
        int t = lower_bound(sumf + 1, sumf + 1 + T, K) - sumf;
        int u = segment_query(root[t], 1, A, K - sumf[t - 1] + 1);
        write_int(u), write_char('\n');
    }
    write_flush();
    return 0;
}