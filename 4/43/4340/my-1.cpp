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

const int MAX_TREE = 200000 + 5;

int N, M, ans;
int root, total_node;
struct Node {
    int son[2], fath;
    int l, r, size;
} node[MAX_TREE];
map<int, int> id;

void init_tree() {
    root = ++ total_node;
    node[root].l = 1;
    node[root].r = N;
    node[root].size = N;
    id[N] = root;
}
inline int which_son(int p) {
    return p == node[node[p].fath].son[1];
}
inline void update(int p) {
    node[p].size = node[node[p].son[0]].size + node[node[p].son[1]].size + (node[p].r - node[p].l + 1);
}
void rotate(int p) {
    int q = node[p].fath, c = which_son(p);
    (node[q].fath ? node[node[q].fath].son[which_son(q)] : root) = p;
    node[p].fath = node[q].fath;
    node[q].fath = p;
    node[node[p].son[c ^ 1]].fath = q;
    node[q].son[c] = node[p].son[c ^ 1];
    node[p].son[c ^ 1] = q;
    node[p].size = node[q].size;
    update(q);
}
void splay(int p) {
    for (int q; q = node[p].fath; rotate(p)) {
        if (node[q].fath && node[node[q].fath].fath) {
            rotate(which_son(p) == which_son(q) ? q : p);
        }
    }
}
inline int get_id(int x) {
    map<int,int>::iterator it;
    it = id.lower_bound(x);
    return it->second;
}
int find_kth(int k) {
    for (int p = root; p; ) {
        int lsz = node[node[p].son[0]].size;
        int len = node[p].r - node[p].l + 1;
        if (k <= lsz) {
            p = node[p].son[0];
        } else if (k <= lsz + len) {
            splay(p);
            return p;
        } else {
            k -= lsz + len;
            p = node[p].son[1];
        }
    }
    return 0;
}
void split(int p, int x) {
    int l = node[p].l, r = node[p].r;
    if (l == x && x == r) return;
    if (l < x) {
        int q = ++ total_node;
        node[q].l = l;
        node[q].r = x - 1;
        node[q].son[0] = node[p].son[0];
        node[node[q].son[0]].fath = q;
        node[p].son[0] = q;
        node[q].fath = p;
        update(q);
        id[x - 1] = q;
    }
    if (x < r) {
        int q = ++ total_node;
        node[q].l = x + 1;
        node[q].r = r;
        node[q].son[1] = node[p].son[1];
        node[node[q].son[1]].fath = q;
        node[p].son[1] = q;
        node[q].fath = p;
        update(q);
        id[r] = q;
    }
    node[p].l = x;
    node[p].r = x;
    update(p);
    id[x] = p;
}

void operate_1(int x, int y) {
    int p = get_id(x);
    splay(p), split(p, x);
    ans = node[node[p].son[0]].size + 1;
    id.erase(x);
    node[p].l = node[p].r = y;
    id[y] = p;
}
void operate_2(int x) {
    int p = get_id(x);
    splay(p), split(p, x);
    ans = node[node[p].son[0]].size + 1;
    int q = node[p].son[0], r = node[p].son[1];
    if (q && !r) {
        node[p].son[1] = node[p].son[0];
        node[p].son[0] = 0;
    } else if (q) {
        for (; node[r].son[0]; r = node[r].son[0]);
        splay(r);
        node[r].son[0] = q;
        node[q].fath = r;
        node[p].son[1] = r;
        node[r].fath = p;
        node[p].son[0] = 0;
        node[p].fath = 0;
        root = p;
        update(r), update(p);
    }
}
void operate_3(int x) {
    int p = get_id(x);
    splay(p), split(p, x);
    ans = node[node[p].son[0]].size + 1;
    int q = node[p].son[0], r = node[p].son[1];
    if (r && !q) {
        node[p].son[0] = node[p].son[1];
        node[p].son[1] = 0;
    } else if (r) {
        for (; node[q].son[1]; q = node[q].son[1]);
        splay(q);
        node[q].son[1] = r;
        node[r].fath = q;
        node[p].son[0] = q;
        node[q].fath = p;
        node[p].son[1] = 0;
        node[p].fath = 0;
        root = p;
        update(q), update(p);
    }
}
void operate_4(int k) {
    int p = find_kth(k);
    k -= node[node[p].son[0]].size;
    ans = node[p].l + k - 1;
}

int main() {
    N = read_int(), M = read_int();
    init_tree();
    for (int i = 1; i <= M; i ++) {
        int op = read_int(), x = read_int() - ans;
        if (op == 1) {
            operate_1(x, read_int() - ans);
        } else if (op == 2) {
            operate_2(x);
        } else if (op == 3) {
            operate_3(x);
        } else {
            operate_4(x);
        }
        printf("%d\n", ans);
    }
    return 0;
}