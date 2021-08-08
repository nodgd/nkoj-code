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

const int MAX_N = 200000 + 5;
const int MAX_NODE = 10000000 + 5;

int root[MAX_N], total_node, tot_, ans;
struct Node {
    int son[2], up, siz;
    int val, max;
} node[MAX_NODE];

void update(int p) {
    Node &a = node[p], &b = node[a.son[0]], &c = node[a.son[1]];
    a.siz = b.siz + c.siz + 1;
    a.max = max(max(b.max, c.max), a.val);
}
void rotate(int &p, int c) {
    int q = node[p].son[c];
    node[p].son[c] = node[q].son[c ^ 1];
    node[q].son[c ^ 1] = p;
    node[q].siz = node[p].siz;
    node[q].max = node[p].max;
    update(p);
    p = q;
}
void insert(int &p, int pos, int val) {
    if (!p) {
        p = ++ total_node;
        node[p].val = val;
        node[p].up = rand();
        node[p].siz = 1;
        node[p].max = val;
        return;
    }
    node[++ total_node] = node[p], p = total_node;
    int lsz = node[node[p].son[0]].siz, c;
    if (pos <= lsz) {
        insert(node[p].son[c = 0], pos, val);
    } else {
        insert(node[p].son[c = 1], pos - lsz - 1, val);
    }
    update(p);
    if (node[p].up < node[node[p].son[c]].up) {
        rotate(p, c);
    }
}
int merge(int p, int q) {
    if (!p || !q) return p | q;
    if (node[p].up > node[q].up) {
        node[++ total_node] = node[p], p = total_node;
        node[p].son[1] = merge(node[p].son[1], q);
        update(p);
        return p;
    } else {
        node[++ total_node] = node[q], q = total_node;
        node[q].son[0] = merge(p, node[q].son[0]);
        update(q);
        return q;
    }
}
void erase(int &p, int pos) {
    int lsz = node[node[p].son[0]].siz;
    if (pos == lsz + 1) {
        p = merge(node[p].son[0], node[p].son[1]);
        return;
    }
    node[++ total_node] = node[p], p = total_node;
    if (pos <= lsz) {
        erase(node[p].son[0], pos);
    } else {
        erase(node[p].son[1], pos - lsz - 1);
    }
    update(p);
}
int query_max(int p, int l, int r) {
    if (l <= 1 && r >= node[p].siz) return node[p].max;
    int pk = node[node[p].son[0]].siz + 1, res = 0;
    if (l <= pk && pk <= r) res = node[p].val;
    if (l < pk) res = max(res, query_max(node[p].son[0], l, r));
    if (pk < r) res = max(res, query_max(node[p].son[1], l - pk, r - pk));
    return res;
}

void init_tree(int n) {
    for (int i = 1; i <= n; i ++) {
        node[i].val = read_int();
        node[i].up = rand();
        node[i].siz = 1;
        node[i].max = node[i].val;
    }
    total_node = n;
    vector<int> s;
    for (int i = 1; i <= n; i ++) {
        int p = 0;
        while (s.size() && node[s.back()].up < node[i].up) {
            node[s.back()].son[1] = p;
            update(p = s.back());
            s.pop_back();
        }
        node[i].son[0] = p;
        s.push_back(i);
    }
    int &p = root[0] = 0;
    while (s.size()) {
        node[s.back()].son[1] = p;
        update(p = s.back());
        s.pop_back();
    }
}
int main() {
    srand(12345);
    int N = read_int(), M = read_int();
    init_tree(N);
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        tot_ = total_node;
        root[i] = root[i - 1];
        N = node[root[i]].siz;
        if (op == 1) {
            int x = read_int(), v = read_int();
            x = (x + ans) % (N + 1);
            v = v ^ ans;
            insert(root[i], x, v);
        } else if (op == 2) {
            int x = read_int();
            x = (x + ans) % N + 1;
            erase(root[i], x);
        } else if (op == 3) {
            int l = read_int(), r = read_int();
            l = (l + ans) % N + 1;
            r = (r + ans + ans) % N + 1;
            if (l > r) swap(l, r);
            ans = query_max(root[i], l, r);
            printf("%d\n", ans);
        } else {
            int k = read_int();
            k = (k + ans) % i;
            root[i] = root[k];
        }
    }
    return 0;
}