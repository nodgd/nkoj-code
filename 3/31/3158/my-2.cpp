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
const int MAX_SEG = 40000000 + 5;

int N, M, lastans, a[MAX_N];
unordered_map<int, set<int>> ap;
int root[MAX_N], total_node;
struct SegmentNode {
    int ls, rs, sum;
} node[MAX_SEG];

void segment_add(int &i, int l, int r, int ay, int av) {
    i = i ? i : ++ total_node;
    node[i].sum += av;
    if (l == r) return;
    int mid = l + r >> 1;
    if (ay <= mid) {
        segment_add(node[i].ls, l, mid, ay, av);
    } else {
        segment_add(node[i].rs, mid + 1, r, ay, av);
    }
}
inline void bit__add(int ax, int ay, int av) {
    if (ay > N) return;
    for (int i = ax; i <= N; i += i & -i) {
        segment_add(root[i], 1, N, ay, av);
    }
}
int segment_query(int i, int l, int r, int qy) {
    if (!i || r <= qy) {
        return node[i].sum;
    }
    int mid = l + r >> 1;
    int res = segment_query(node[i].ls, l, mid, qy);
    if (mid + 1 <= qy) {
        res += segment_query(node[i].rs, mid + 1, r, qy);
    }
    return res;
}
inline int bit__query(int qx, int qy) {
    int res = 0;
    for (int i = qx; i >= 1; i -= i & -i) {
        res += segment_query(root[i], 1, N, qy);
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
    bit__add(k, kl + 1, ty);
    bit__add(k, k + 1, -ty);
    bit__add(kr, kl + 1, -ty);
    bit__add(kr, k + 1, ty);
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
            lastans = bit__query(y, x);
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