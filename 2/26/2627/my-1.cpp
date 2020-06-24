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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 100000 + 5;
const double SCAP = 0.85;
const int P = 479 << 21 | 1;
const int BASE = 37;

int N, bp[MAX_N], p[MAX_N];
char s0[MAX_N];

struct ScapegoatNode {
    int c, ha;
    int son[2], siz;
} node[MAX_N];
struct ScapegoatTree {
    int root, n, *reb;
    void update(int i) {
        int ls = node[i].son[0];
        int rs = node[i].son[1];
        int sz = node[rs].siz;
        node[i].ha = (1ll * node[ls].ha * bp[sz + 1] + 1ll * node[i].c * bp[sz] + node[rs].ha) % P;
    }
    void build(int &i, int l, int r) {
        int mid = l + r >> 1;
        i = p[mid];
        node[i].siz = r - l + 1;
        node[i].son[0] = node[i].son[1] = 0;
        if (l < mid) {
            build(node[i].son[0], l, mid - 1);
        }
        if (mid < r) {
            build(node[i].son[1], mid + 1, r);
        }
        update(i);
    }
    void init_build() {
        n = N;
        for (int i = 1; i <= n; i ++) {
            p[i] = i;
            node[i].c = s0[i] - 'a' + 1;
        }
        build(root, 1, n);
    }
    void dfs_collect(int i) {
        if (node[i].son[0]) {
            dfs_collect(node[i].son[0]);
        }
        p[++ n] = i;
        if (node[i].son[1]) {
            dfs_collect(node[i].son[1]);
        }
    }
    void rebuild(int &i) {
        n = 0;
        dfs_collect(i);
        build(i, 1, n);
    }
    void __insert(int &i, int pos, int c, char rbf) {
        if (!i) {
            i = ++ N;
            node[i].c = c;
            node[i].ha = c;
            node[i].siz = 1;
            return;
        }
        node[i].siz ++;
        int lsz = node[node[i].son[0]].siz;
        if (pos <= lsz) {
            __insert(node[i].son[0], pos, c, rbf | lsz + 1 > node[i].siz * SCAP);
        } else {
            int rsz = node[node[i].son[1]].siz;
            __insert(node[i].son[1], pos - lsz - 1, c, rbf | rsz + 1 > node[i].siz * SCAP);
        }
        update(i);
        if (!rbf && max(node[node[i].son[0]].siz, node[node[i].son[1]].siz) > node[i].siz * SCAP) {
            rebuild(i);
        }
    }
    void insert(int pos, char ch) {
        __insert(root, pos, ch - 'a' + 1, 0);
    }
    void __modify(int &i, int pos, int c) {
        int lsz = node[node[i].son[0]].siz;
        if (pos <= lsz) {
            __modify(node[i].son[0], pos, c);
        } else if (pos == lsz + 1) {
            node[i].c = c;
        } else {
            __modify(node[i].son[1], pos - lsz - 1, c);
        }
        update(i);
    }
    void modify(int pos, char ch) {
        __modify(root, pos, ch - 'a' + 1);
    }
    int __query(int i, int ql, int qr) {
        int lsz = node[node[i].son[0]].siz;
        if (ql <= 1 && node[i].siz <= qr) {
            return node[i].ha;
        }
        int res_l = 0, res_r = 0;
        if (node[i].son[0] && ql <= lsz) {
            res_l = __query(node[i].son[0], ql, min(qr, lsz));
        }
        if (node[i].son[1] && qr >= lsz + 2) {
            res_r = __query(node[i].son[1], max(1, ql - lsz - 1), qr - lsz - 1);
        }
        int res =  qr <= lsz ? res_l : ql >= lsz + 2 ? res_r : 
            (1ll * res_l * bp[qr - lsz] + 1ll * node[i].c * bp[qr - lsz - 1] + res_r) % P;
        return res;
    }
    int query(int ql, int qr) {
        return __query(root, ql, qr);
    }
} tr;

int query(int x, int y) {
    int r = N - x + 1, l = x == y ? r : 0;
    while (l < r) {
        int mid = l + r + 1 >> 1;
        int hx = tr.query(x, x + mid - 1);
        int hy = tr.query(y, y + mid - 1);
        if (hx == hy) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    return l;
}

int main() {
    N = read_string(s0 + 1);
    bp[0] = 1;
    for (int i = 1; i <= N; i ++) {
        bp[i] = 1ll * bp[i - 1] * BASE % P;
    }
    tr.init_build();
    int Q = read_int();
    while (Q --) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        if (op == 'Q') {
            int x = read_int();
            int y = read_int();
            int res = query(x, y);
            printf("%d\n", res);
        } else if (op == 'R') {
            int x = read_int();
            while ((op = read_char()) < 'a');
            tr.modify(x, op);
        } else {
            int x = read_int();
            while ((op = read_char()) < 'a');
            tr.insert(x, op);
        }
    }
    return 0;
}