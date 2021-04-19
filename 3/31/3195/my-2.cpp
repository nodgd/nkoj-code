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

const int MAX_N = 70000 + 5;
const int MAX_SEG = 40000000 + 5;
const int V = 70000;

int N, M, last_ans;

namespace SEG {
    struct Node {
        int son[2], cnt;
        inline void clear() {
            son[0] = son[1] = cnt = 0;
        }
    } node[MAX_SEG];
    int total_node;
    int nv, ver[MAX_SEG];

    inline int new_node() {
        return nv ? ver[nv --] : ++ total_node;
    }
    void recycle(int i) {
        if (!i) return;
        if (node[i].son[0]) {
            recycle(node[i].son[0]);
        }
        if (node[i].son[1]) {
            recycle(node[i].son[1]);
        }
        node[i].clear();
        ver[++ nv] = i;
    }
    void modify(int &i, int l, int r, int pos, int val) {
        i = i ? i : new_node();
        node[i].cnt += val;
        if (l == r) return;
        pos <= l + r >> 1 ? 
        modify(node[i].son[0], l, l + r >> 1, pos, val) :
        modify(node[i].son[1], l + r + 2 >> 1, r, pos, val);
    }
    int merge(int i, int j, int l, int r) {
        if (!i && !j) return 0;
        int k = new_node();
        node[k].cnt = node[i].cnt + node[j].cnt;
        node[k].son[0] = merge(node[i].son[0], node[j].son[0], l, l + r >> 1);
        node[k].son[1] = merge(node[i].son[1], node[j].son[1], l + r + 2 >> 1, r);
        return k;
    }
    int query(int i[], int ni, int k) {
        int l = 0, r = V;
        while (l < r) {
            int lcnt = 0;
            for (int j = 1; j <= ni; j ++) {
                lcnt += node[node[i[j]].son[0]].cnt;
            }
            for (int j = 1; j <= ni; j ++) {
                i[j] = node[i[j]].son[k > lcnt];
            }
            k > lcnt ?
            l = l + r + 2 >> 1, k -= lcnt :
            r = l + r >> 1;
        }
        return l;
    }
}
namespace AVL {
    struct Node {
        int val, root;
        int son[2], siz, hei;
    } node[MAX_N];
    int root;
    int nv, frag_root, ver[MAX_N];

    inline void update(int i, int ty = 1) {
        Node &p = node[i];
        p.siz = node[p.son[0]].siz + node[p.son[1]].siz + 1;
        p.hei = max(node[p.son[0]].hei, node[p.son[1]].hei) + 1;
        if (ty) {
            node[i].root = SEG::merge(node[node[i].son[0]].root, node[node[i].son[1]].root, 0, V);
            SEG::modify(node[i].root, 0, V, node[i].val, 1);
        }
    }
    void build(int &i, int l, int r) {
        i = l + r >> 1;
        if (l < i) build(node[i].son[0], l, i - 1);
        if (i < r) build(node[i].son[1], i + 1, r);
        update(i);
    }
    void collect(int i, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return (void)(ver[++ nv] = node[i].root);
        int p = l + node[node[i].son[0]].siz;
        if (ql <= p && p <= qr) SEG::modify(frag_root, 0, V, node[i].val, 1);
        if (ql < p && l < p) collect(node[i].son[0], l, p - 1, ql, qr);
        if (p < qr && p < r) collect(node[i].son[1], p + 1, r, ql, qr);
    }
    int query(int l, int r, int k) {
        collect(root, 1, N, l, r);
        ver[++ nv] = frag_root;
        k = SEG::query(ver, nv, k);
        SEG::recycle(frag_root);
        nv = frag_root = 0;
        return k;
    }
    void modify(int i, int pos, int &val) {
        SEG::modify(node[i].root, 0, V, val, 1);
        int lsiz = node[node[i].son[0]].siz;
        if (pos <= lsiz) {
            modify(node[i].son[0], pos, val);
        } else if (pos == lsiz + 1) {
            swap(val, node[i].val);
        } else {
            modify(node[i].son[1], pos - lsiz - 1, val);
        }
        SEG::modify(node[i].root, 0, V, val, -1);
    }
    void rotate(int &i, int c) {
        int j = node[i].son[c];
        node[i].son[c] = node[j].son[c ^ 1];
        node[j].son[c ^ 1] = i;
        node[j].siz = node[i].siz;
        node[i].siz = node[node[i].son[0]].siz + node[node[i].son[1]].siz + 1;
        SEG::recycle(node[j].root);
        node[j].root = node[i].root;
        update(i), update(j, 0);
        i = j;
    }
    void insert(int &i, int pos, int j) {
        if (!i) return i = j, update(i);
        node[i].siz ++;
        SEG::modify(node[i].root, 0, V, node[j].val, 1);
        int lsiz = node[node[i].son[0]].siz + 1;
        int c = pos > lsiz;
        insert(node[i].son[c], pos - c * lsiz, j);
        if (node[node[i].son[c]].hei == node[node[i].son[c ^ 1]].hei + 2) {
            if (node[node[node[i].son[c]].son[c ^ 1]].hei > node[node[node[i].son[c]].son[c]].hei) {
                rotate(node[i].son[c], c ^ 1);
            }
            rotate(i, c);
        }
        update(i, 0);
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        AVL::node[i].val = read_int();
        AVL::ver[i] = i;
    }
    AVL::build(AVL::root, 1, N);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        char op = read_char();
        for (; op < 'A' ; op = read_char());
        if (op == 'Q') {
            int l = read_int() ^ last_ans;
            int r = read_int() ^ last_ans;
            int k = read_int() ^ last_ans;;
            last_ans = AVL::query(l, r, k);
            printf("%d\n", last_ans);
        } else if (op == 'M') {
            int p = read_int() ^ last_ans;
            int v = read_int() ^ last_ans;
            AVL::modify(AVL::root, p, v);
        } else {
            int p = read_int() ^ last_ans;
            int v = read_int() ^ last_ans;
            AVL::node[++ N].val = v;
            AVL::insert(AVL::root, p, N);
        }
    }
    fprintf(stderr, "clock=%d SEG::total_node=%d\n", clock(), SEG::total_node);
    return 0;
}