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

const int MAX_N = 200000 + 5;
const int MAX_SEG_0 = 1 << 19 | 5;
const int MAX_SEG_1 = 50000000 + 5;

int N, M, lastans, a[MAX_N];
unordered_map<int, set<int>> ap;
int root[MAX_SEG_0], total_node;
struct SegmentNode {
    int ls, rs, sum;
} node[MAX_SEG_1];

void segment_1_add(int &i, int l, int r, int ay, int av) {
    i = i ? i : ++ total_node;
    node[i].sum += av;
    if (l == r) return;
    int mid = l + r >> 1;
    if (ay <= mid) {
        segment_1_add(node[i].ls, l, mid, ay, av);
    } else {
        segment_1_add(node[i].rs, mid + 1, r, ay, av);
    }
}
void segment_0_add(int i, int l, int r, int ax, int ay, int av) {
    segment_1_add(root[i], 1, N, ay, av);
    if (l == r) return;
    int mid = l + r >> 1;
    if (ax <= mid) {
        segment_0_add(i << 1, l, mid, ax, ay, av);
    } else {
        segment_0_add(i << 1 | 1, mid + 1, r, ax, ay, av);
    }
}
int segment_1_query(int i, int l, int r, int qy) {
    if (!i || r <= qy) {
        return node[i].sum;
    }
    int mid = l + r >> 1;
    int res = segment_1_query(node[i].ls, l, mid, qy);
    if (mid + 1 <= qy) {
        res += segment_1_query(node[i].rs, mid + 1, r, qy);
    }
    return res;
}
int segment_0_query(int i, int l, int r, int qx, int qy) {
    if (r <= qx) {
        return segment_1_query(root[i], 1, N, qy);
    }
    int mid = l + r >> 1;
    int res = segment_0_query(i << 1, l, mid, qx, qy);
    if (mid + 1 <= qx) {
        res += segment_0_query(i << 1 | 1, mid + 1, r, qx, qy);
    }
    return res;
}

void find_left_right(set<int> &p, int k, int &kl, int &kr) {
    auto it = p.upper_bound(k);
    kr = it == p.end() ? N + 1 : *it;
    kl = -- it == p.begin() ? 0 : *-- it;
}
void op_insert_erase(int k, int ty) {
    if (ty == 1 && !ap.count(a[k])) {
        ap[a[k]] = set<int>();
    }
    set<int> &p = ap[a[k]];
    if (ty == 1) p.insert(k);
    int kl, kr;
    find_left_right(p, k, kl, kr);
    segment_0_add(1, 1, N, k, kl + 1, ty);
    if (k + 1 <= N) segment_0_add(1, 1, N, k, k + 1, -ty);
    if (kr <= N) segment_0_add(1, 1, N, kr, kl + 1, -ty);
    if (kr <= N && k + 1 <= N)segment_0_add(1, 1, N, kr, k + 1, ty);
    if (ty == -1) p.erase(k);
}
int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        op_insert_erase(i, 1);
    }
    while (M --) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int x = read_int() ^ lastans;
        int y = read_int() ^ lastans;
        if (op == 'A') {
            lastans = segment_0_query(1, 1, N, y, x);
            printf("%d\n", lastans);
        } else {
            op_insert_erase(x, -1);
            a[x] = y;
            op_insert_erase(x, 1);
        }
    }
    fprintf(stderr, "clock=%d, total_node=%d\n", clock(), total_node);
    return 0;
}