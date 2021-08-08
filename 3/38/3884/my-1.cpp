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
    *s = 0;
    return s - s0;
}

const int MAX_N = 4000000 + 5;

int root, total_node;
struct Node {
    int son[2], siz;
    int up: 16, v: 16;
    int s, sl, sr, sm;
    int lzc: 16, lzr: 16;
} node[MAX_N];

void update(int p) {
    Node &a = node[p];
    Node &b = node[a.son[0]], &c = node[a.son[1]];
    a.siz = b.siz + c.siz + 1;
    a.s = b.s + a.v + c.s;
    a.sl = max(b.sl, b.s + a.v + c.sl);
    a.sr = max(c.sr, c.s + a.v + b.sr);
    a.sm = max(max(b.sm, c.sm), b.sr + a.v + c.sl);
    a.lzc = 0x3fff;
    a.lzr = 0;
}
void modify_sub(int p, int v) {
    Node &a = node[p];
    a.v = v;
    a.s = v * a.siz;
    if (v >= 0) a.sl = a.sr = a.sm = a.s;
    else a.sl = a.sr = 0, a.sm = v;
    a.lzc = v;
    a.lzr = 0;
}
void pushdown(int p) {
    Node &a = node[p];
    if (a.lzc != 0x3fff) {
        if (a.son[0]) modify_sub(a.son[0], a.lzc);
        if (a.son[1]) modify_sub(a.son[1], a.lzc);
        a.lzc = 0x3fff;
        a.lzr = 0;
    }
    if (a.lzr) {
        swap(a.son[0], a.son[1]);
        node[a.son[0]].lzr ^= 1;
        swap(node[a.son[0]].sl, node[a.son[0]].sr);
        node[a.son[1]].lzr ^= 1;
        swap(node[a.son[1]].sl, node[a.son[1]].sr);
        a.lzr = 0;
    }
}

void split(int p, int &q, int &r, int qsz) {
    if (!p) { q = 0, r = 0; return; }
    pushdown(p);
    int lsz = node[node[p].son[0]].siz;
    if (qsz <= lsz) {
        split(node[p].son[0], q, node[p].son[0], qsz);
        update(r = p);
    } else {
        split(node[p].son[1], node[p].son[1], r, qsz - lsz - 1);
        update(q = p);
    }
}
int merge(int p, int q) {
    if (!p || !q) return p + q;
    if (node[p].up > node[q].up) {
        pushdown(p);
        node[p].son[1] = merge(node[p].son[1], q);
        update(p);
        return p;
    } else {
        pushdown(q);
        node[q].son[0] = merge(p, node[q].son[0]);
        update(q);
        return q;
    }
}
int build_tree(int n) {
    int p = 0;
    for (int i = 1; i <= n; i ++) {
        int q = ++ total_node;
        node[q].up = rand();
        node[q].siz = 1;
        modify_sub(q, read_int());
        p = merge(p, q);
    }
    return p;
}
void op_insert() {
    int pos = read_int(), pl, pr;
    split(root, pl, pr, pos);
    int pm = build_tree(read_int());
    root = merge(merge(pl, pm), pr);
}
void op_delete() {
    int pos = read_int() - 1, n = read_int(), pl, pm, pr;
    split(root, pl, pm, pos);
    split(pm, pm, pr, n);
    root = merge(pl, pr);
}
void op_makesame() {
    int pos = read_int() - 1, n = read_int(), pl, pm, pr;
    split(root, pl, pm, pos);
    split(pm, pm, pr, n);
    modify_sub(pm, read_int());
    root = merge(merge(pl, pm), pr);
}
void op_reverse() {
    int pos = read_int() - 1, n = read_int(), pl, pm, pr;
    split(root, pl, pm, pos);
    split(pm, pm, pr, n);
    node[pm].lzr ^= 1;
    swap(node[pm].sl, node[pm].sr);
    root = merge(merge(pl, pm), pr);
}
void op_getsum() {
    int pos = read_int() - 1, n = read_int(), pl, pm, pr;
    split(root, pl, pm, pos);
    split(pm, pm, pr, n);
    printf("%d\n", node[pm].s);
    root = merge(merge(pl, pm), pr);
}
void op_maxsum() {
    printf("%d\n", node[root].sm);
}
int main() {
    srand(12345);
    int n = read_int(), M = read_int();
    node[0].sm = -2e9;
    root = build_tree(n);
    for (char op[20] = {}; M --; ) {
        read_string(op);
        if (op[2] == 'S') {
            op_insert();
        } else if (op[2] == 'L') {
            op_delete();
        } else if (op[2] == 'K') {
            op_makesame();
        } else if (op[2] == 'V') {
            op_reverse();
        } else if (op[2] == 'T') {
            op_getsum();
        } else {
            op_maxsum();
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}