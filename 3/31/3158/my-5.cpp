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

typedef double f64;
const int MAX_N = 200000 + 5;
const int MAX_TR = 5000000;
const f64 SCAPE = 0.833;

int N, Q, ans;
int A, a[MAX_N];
set<int> ap[MAX_N];
int cl[MAX_N], cr[MAX_N];

int total, *bad;
struct TreeNode {
    int son[2], key;
    int siz: 24, self: 8;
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
    int query(int ql) {
        int i = root, res = 0;
        while (i) {
            if (ql <= node[i].key) {
                res += node[node[i].son[1]].siz + node[i].self;
                i = node[i].son[0];
            } else {
                i = node[i].son[1];
            }
        }
        return res;
    }
} tr[MAX_N];

void modify(int u, int v, int d) {
    if (u < 1)  {
        for (int p = v; p >= 1; p -= p & -p) cl[p] += d;
    } else if (v > N) {
        for (int p = u; p <= N; p += p & -p) cr[p] += d;
    } else {
        for (int p = u; p <= N; p += p & -p) {
            d == 1 ? tr[p].insert(v) : tr[p].erase(v);
        }
    }
}
int query(int l, int r) {
    int res = 0;
    for (int p = l - 1; p >= 1; p -= p & -p) res += cr[p];
    for (int p = r + 1; p <= N; p += p & -p) res += cl[p];
    for (int p = l - 1; r < N && p >= 1; p -= p & -p) {
        res += tr[p].query(r + 1);
    }
    return res;
}
void get_neighbor(const set<int> &s, int p, int &l, int &r) {
    auto i = s.find(p), j = i;
    l = i == s.begin() ? 0 : *-- i;
    r = ++ j == s.end() ? N + 1 : *j;
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1, j; i <= N; i ++) {
        a[i] = read_int();
        ap[a[i]].insert(i);
    }
    for (int x = 1, l; x <= N; x ++) {
        if (ap[x].empty()) continue;
        A ++, l = 0;
        for (int p: ap[x]) modify(l, p, 1), l = p;
        modify(l, N + 1, 1);
    }
    for (int i = 1; i <= Q; i ++) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int k = read_int() ^ ans, y = read_int() ^ ans, x, l = k, r = y;
        if (op == 'C') {
            assert(1 <= k && k <= N && 1 <= y && y <= N);
            if ((x = a[k]) == y) continue;
            get_neighbor(ap[x], k, l, r);
            modify(l, k, -1);
            modify(k, r, -1);
            if (1 <= l || r <= N) modify(l, r, 1);
            ap[x].erase(k);
            A -= ap[x].empty();
            a[k] = y;
            A += ap[y].empty();
            ap[y].insert(k);
            get_neighbor(ap[y], k, l, r);
            if (1 <= l || r <= N) modify(l, r, -1);
            modify(l, k, 1);
            modify(k, r, 1);
        } else {
            assert(1 <= l && l <= r && r <= N);
            ans = A - query(l, r);
            write_int(ans), write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d total=%d\n", clock(), total);
    return 0;
}