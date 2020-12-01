//主席树无脑上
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
const int MAX_SEG = 1.01e8 + 5;

int N, Op, a[MAX_N];
int K, al[35], av[35];
map<int,int> vl;
int Q, total_node, ans, root[MAX_N];
struct SegmentNode {
    int ls, rs, cnt;
} node[MAX_SEG];

void segment_modify(int &i, int l, int r, int mp, int mv) {
    i = i ? i : ++ total_node;
    node[i].cnt += mv;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (mp <= mid) {
        segment_modify(node[i].ls, l, mid, mp, mv);
    } else {
        segment_modify(node[i].rs, mid + 1, r, mp, mv);
    }
}
void segment_merge(int &i, int j, int l, int r) {
    if (!i || !j) {
        i |= j;
        return;
    }
    node[i].cnt += node[j].cnt;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    segment_merge(node[i].ls, node[j].ls, l, mid);
    segment_merge(node[i].rs, node[j].rs, mid + 1, r);
}
void segment_query(int i, int j, int l, int r, int ql, int qr) {
    if (i == j || ql <= l && r <= qr) {
        ans += node[j].cnt - node[i].cnt;
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(node[i].ls, node[j].ls, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(node[i].rs, node[j].rs, mid + 1, r, ql, qr);
    }
}

int main() {
    N = read_int();
    Op = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        K ++, al[K] = i, av[K] = -1;
        int k = 0;
        for (int j = 1; j <= K; j ++) {
            if (j == K || (av[j] & a[i]) != (av[j + 1] & a[i])) {
                int v = av[j] & a[i];
                if (v != av[j]) {
                    if (vl.count(v)) {
                        segment_modify(root[i], 1, N, vl[v], -1);
                    }
                    vl[v] = al[j];
                    segment_modify(root[i], 1, N, al[j], 1);
                }
                k ++, al[k] = al[j], av[k] = v;
            }
        }
        K = k;
        segment_merge(root[i], root[i - 1], 1, N);
    }
    fprintf(stderr, "total_node=%d, clock=%d\n", total_node, clock());

    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int l = read_int();
        int r = read_int();
        l = (l ^ ans * Op) % N + 1;
        r = (r ^ ans * Op) % N + 1;
        swap(l, l < r ? l : r);
        ans = 0;
        segment_query(root[l - 1], root[r], 1, N, l, r);
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}