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

const int MAX_N = 400000 + 5;
const int MAX_SEG = 10000000 + 5;

int N, total_node;
i64 ans;
struct SegmentNode {
    int ls, rs, cnt;
} node[MAX_SEG];

void segment_insert(int &i, int l, int r, int pos) {
    i = i ? i : ++ total_node;
    node[i].cnt ++;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_insert(node[i].ls, l, mid, pos);
    } else {
        segment_insert(node[i].rs, mid + 1, r, pos);
    }
}
i64 segment_merge(int &i, int i1, int i2, int l, int r) {
    if (!i1 || !i2) {
        i = i1 | i2;
        return 0;
    }
    i = ++ total_node;
    node[i].cnt = node[i1].cnt + node[i2].cnt;
    int mid = l + r >> 1;
    i64 res = 1ll * node[node[i1].rs].cnt * node[node[i2].ls].cnt;
    res += segment_merge(node[i].ls, node[i1].ls, node[i2].ls, l, mid);
    res += segment_merge(node[i].rs, node[i1].rs, node[i2].rs, mid + 1, r);
    return res;
}
int read_tree() {
    int x, rt0 = 0, rt1 = 0;
    if (x = read_int()) {
        segment_insert(rt0, 1, N, x);
        return rt0;
    } else {
        rt0 = read_tree();
        rt1 = read_tree();
        i64 s = 1ll * node[rt0].cnt * node[rt1].cnt;
        i64 t = segment_merge(rt0, rt0, rt1, 1, N);
        ans += min(t, s - t);
        return rt0;
    }
}

int main() {
    N = read_int();
    read_tree();
    printf("%lld\n", ans);
    return 0;
}