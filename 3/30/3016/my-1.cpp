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
const int MAX_SEG = 1 << 18 | 5;
const int MAX_TREE = 20000000 + 5;

int N, M, Q;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int dfi[MAX_N][2], dfi_;
int root[MAX_SEG], total_node;
vector<int> son[MAX_N];
struct SegmentNode {
    int cnt, ls, rs;
} node[MAX_TREE];

void dfs(int u, int fa) {
    dfi[u][0] = ++ dfi_;
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa) {
            dfs(ey[j], u);
        }
    }
    dfi[u][1] = dfi_;
}

void segment_2_modify(int &i, int l, int r, int y, int d) {
    i = i ? i : ++ total_node;
    node[i].cnt += d;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (y <= mid) {
        segment_2_modify(node[i].ls, l, mid, y, d);
    } else {
        segment_2_modify(node[i].rs, mid + 1, r, y, d);
    }
}
void segment_1_modify(int i, int l, int r, int x, int y, int d) {
    segment_2_modify(root[i], 1, N, y, d);
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (x <= mid) {
        segment_1_modify(i << 1, l, mid, x, y, d);
    } else {
        segment_1_modify(i << 1 | 1, mid + 1, r, x, y, d);
    }
}

int segment_2_query(int i, int l, int r, int yl, int yr) {
    if (!i || !node[i].cnt || yl <= l && r <= yr) {
        return node[i].cnt;
    }
    int mid = l + r >> 1, res = 0;
    if (yl <= mid) {
        res += segment_2_query(node[i].ls, l, mid, yl, yr);
    }
    if (mid + 1 <= yr) {
        res += segment_2_query(node[i].rs, mid + 1, r, yl, yr);
    }
    return res;
}
int segment_1_query(int i, int l, int r, int xl, int xr, int yl, int yr) {
    if (xl <= l && r <= xr) {
        return segment_2_query(root[i], 1, N, yl, yr);
    }
    int mid = l + r >> 1, res = 0;
    if (xl <= mid) {
        res += segment_1_query(i << 1, l, mid, xl, xr, yl, yr);
    }
    if (mid + 1 <= xr) {
        res += segment_1_query(i << 1 | 1, mid + 1, r, xl, xr, yl, yr);
    }
    return res;
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs(1, 0);
    for (int u = 1; u <= N; u ++) {
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (dfi[u][0] < dfi[v][0]) {
                son[u].push_back(v);
            }
        }
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        swap(x, dfi[x][0] < dfi[y][0] ? x : y);
        segment_1_modify(1, 1, N, dfi[x][0], dfi[y][0], 1);
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        int x = read_int();
        int y = read_int();
        swap(x, dfi[x][0] < dfi[y][0] ? x : y);
        if (op == 1) {
            segment_1_modify(1, 1, N, dfi[x][0], dfi[y][0], 1);
        } else if (op == 2) {
            segment_1_modify(1, 1, N, dfi[x][0], dfi[y][0], -1);
        } else {
            int res = 0;
            if (dfi[y][0] <= dfi[x][1]) {
                int fy = *lower_bound(son[x].begin(), son[x].end(), y, [&] (int u, int v) {
                    return dfi[u][1] < dfi[v][1];
                });
                res += segment_1_query(1, 1, N, 1, dfi[fy][0] - 1, dfi[y][0], dfi[y][1]);
                if (dfi[fy][1] < N) {
                    res += segment_1_query(1, 1, N, dfi[y][0], dfi[y][1], dfi[fy][1] + 1, N);
                }
            } else {
                res += segment_1_query(1, 1, N, dfi[x][0], dfi[x][1], dfi[y][0], dfi[y][1]);
            }
            printf("%d\n", res);
        }
    }
    return 0;
}