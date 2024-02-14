// 线段树套替罪羊树，还不如线段树套线段树呢，嗐！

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

const int MAX_N = 50000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const int MAX_TR = 2000000 + 5;
const int INF32 = 0x7fffffff;
const double SCAPE = 0.833;

int N, Q;
int A, a[MAX_N], ar[MAX_N << 1];
int q[MAX_N][4];

int total, *bad;
struct TreeNode {
    int son[2], key;
    int siz, self;
} node[MAX_TR];
struct ScapegoatTree {
    int root;
    inline void __update(int i) {
        node[i].siz = node[node[i].son[0]].siz + node[node[i].son[1]].siz + node[i].self;
    }
    void __dfs_collect(int i, int p[], int &n) {
        if (node[i].son[0]) __dfs_collect(node[i].son[0], p, n);
        if (node[i].self) p[++ n] = i;
        if (node[i].son[1]) __dfs_collect(node[i].son[1], p, n);
    }
    void __conq_build(int &i, int p[], int l, int r) {
        int mid = l + r >> 1;
        i = p[mid];
        node[i].son[0] = node[i].son[1] = 0;
        if (l < mid) __conq_build(node[i].son[0], p, l, mid - 1);
        if (mid < r) __conq_build(node[i].son[1], p, mid + 1, r);
        __update(i);
    }
    void __rebuild() {
        int &rt = *bad, n = 0;
        static int p[MAX_N];
        __dfs_collect(rt, p, n);
        __conq_build(rt, p, 1, n);
    }
    void __insert(int &i, int key) {
        if (!i) {
            i = ++ total;
            node[i].key = key;
            node[i].siz = 1;
            node[i].self = 1;
            return;
        }
        node[i].siz ++;
        if (node[i].key == key) {
            node[i].self = 1;
            return;
        }
        int c = node[i].key < key;
        __insert(node[i].son[c], key);
        if (node[node[i].son[c]].siz > node[i].siz * SCAPE) bad = &i;
    }
    void insert(int key) {
        bad = NULL;
        __insert(root, key);
        if (bad) __rebuild();
    }
    void __erase(int &i, int key) {
        node[i].siz --;
        if (node[i].key == key) return (void)(node[i].self = 0);
        int c = node[i].key < key;
        __erase(node[i].son[c], key);
    }
    void erase(int key) {
        __erase(root, key);
    }

    int __query_cnt(int i, int l, int r, int ql, int qr) {
        if (!i) return 0;
        if (ql <= l && r <= qr) {
            return node[i].siz;
        }
        int res = 0;
        if (ql <= node[i].key && node[i].key <= qr) {
            res += node[i].self;
        }
        if (ql < node[i].key) {
            res += __query_cnt(node[i].son[0], l, node[i].key - 1, ql, qr);
        }
        if (node[i].key < qr) {
            res += __query_cnt(node[i].son[1], node[i].key + 1, r, ql, qr);
        }
        return res;
    }
    int query_cnt(int ql, int qr) {
        return __query_cnt(root, 1, N, ql, qr);
    }
} tr[MAX_SEG];

#define mid (l + r >> 1)
int segment_query_cnt(int i, int l, int r, int v, int ql, int qr) {
    if (r <= v) return tr[i].query_cnt(ql, qr);
    int res = segment_query_cnt(i << 1, l, mid, v, ql, qr);
    if (mid < v) res += segment_query_cnt(i << 1 | 1, mid + 1, r, v, ql, qr);
    return res;
}
int segment_query_kth(int i, int l, int r, int k, int ql, int qr) {
    if (l == r) return l;
    int lcnt = tr[i << 1].query_cnt(ql, qr);
    return k <= lcnt ?
    segment_query_kth(i << 1, l, mid, k, ql, qr) :
    segment_query_kth(i << 1 | 1, mid + 1, r, k - lcnt, ql, qr);
}
int segment_query_prev(int i, int l, int r, int v, int ql, int qr) {
    if (r <= v) {
        int cnt = tr[i].query_cnt(ql, qr);
        return !cnt ? 0 : segment_query_kth(i, l, r, cnt, ql, qr);
    } else {
        int res = v <= mid ? 0 : segment_query_prev(i << 1 | 1, mid + 1, r, v, ql, qr);
        return res ? res : segment_query_prev(i << 1, l, mid, v, ql, qr);
    }
}
int segment_query_next(int i, int l, int r, int v, int ql, int qr) {
    if (v <= l) {
        int cnt = tr[i].query_cnt(ql, qr);
        return !cnt ? 0 : segment_query_kth(i, l, r, 1, ql, qr);
    } else {
        int res = mid < v ? 0 : segment_query_next(i << 1, l, mid, v, ql, qr);
        return res ? res : segment_query_next(i << 1 | 1, mid + 1, r, v, ql, qr);
    }
}
void segment_modify(int i, int l, int r, int v, int p, int d) {
    d == 1 ? tr[i].insert(p) : tr[i].erase(p);
    if (l < r) v <= mid ? 
    segment_modify(i << 1, l, mid, v, p, d) :
    segment_modify(i << 1 | 1 , mid + 1, r, v, p, d);
}
#undef mid

void op_1(int l, int r, int v) {
    v = lower_bound(ar + 1, ar + 1 + A, v) - ar - 1;
    int res = segment_query_cnt(1, 1, A, v, l, r);
    printf("%d\n", res + 1);
}
void op_2(int l, int r, int k) {
    int res = segment_query_kth(1, 1, A, k, l, r);
    printf("%d\n", ar[res]);
}
void op_3(int p, int v) {
    segment_modify(1, 1, A, a[p], p, -1);
    a[p] = lower_bound(ar + 1, ar + 1 + A, v) - ar;
    segment_modify(1, 1, A, a[p], p, 1);
}
void op_4(int l, int r, int v) {
    v = lower_bound(ar + 1, ar + 1 + A, v) - ar - 1;
    int res = v < 1 ? 0 : segment_query_prev(1, 1, A, v, l, r);
    printf("%d\n", res ? ar[res] : -INF32);
}
void op_5(int l, int r, int v) {
    v = upper_bound(ar + 1, ar + 1 + A, v) - ar;
    int res = v > A ? 0 : segment_query_next(1, 1, A, v, l, r);
    printf("%d\n", res ? ar[res] : INF32);
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = ar[i] = read_int();
    }
    a[N + 1] = INF32;
    a[N + 2] = -INF32;
    A = N + 2;
    for (int i = 1; i <= Q; i ++) {
        int op = q[i][0] = read_int();
        q[i][1] = read_int();
        q[i][2] = read_int();
        if (op == 3) {
            ar[++ A] = q[i][2];
        } else {
            q[i][3] = read_int();
        }
    }

    sort(ar + 1, ar + 1 + A);
    A = unique(ar + 1, ar + 1 + A) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
        segment_modify(1, 1, A, a[i], i, 1);
    }
    for (int i = 1; i <= Q; i ++) {
        int op = q[i][0];
        if (op == 1) {
            op_1(q[i][1], q[i][2], q[i][3]);
        } else if (op == 2) {
            op_2(q[i][1], q[i][2], q[i][3]);
        } else if (op == 3) {
            op_3(q[i][1], q[i][2]);
        } else if (op == 4) {
            op_4(q[i][1], q[i][2], q[i][3]);
        } else {
            op_5(q[i][1], q[i][2], q[i][3]);
        }
    }
    fprintf(stderr, "clock=%d total=%d\n", clock(), total);
    return 0;
}