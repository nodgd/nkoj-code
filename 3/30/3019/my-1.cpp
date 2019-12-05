#include <stdio.h>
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

typedef long long i64;

const int MAX_N = 100000 + 5;

int N, C, D;
struct Machine {
    int d, p, r, g;
    inline bool operator < (const Machine &m) const {
        return d < m.d;
    }
};
Machine a[MAX_N];
i64 f[MAX_N], u[MAX_N], v[MAX_N];
struct TreapNode {
    int son[2], up, lid, rid;
};
TreapNode node[MAX_N];
struct Treap {
    int root;
    Treap() : root(0){
    }
    static int node_cmp(int i, int j) {
        return v[i] < v[j] || (v[i] == v[j] && u[i] < u[j]);
    }
    static int node_corss(int i, int j, int k) {
        i64 t = (v[j] - v[i]) * (u[k] - u[i]) - (v[k] - v[i]) * (u[j] - u[i]);
        return t > 0 ? 1 : t < 0 ? -1 : 0;
    }
    static int node_check(int i, int j, int d) {
        i64 t = (u[i] - 1ll * v[i] * d) - (u[j] - 1ll * v[j] * d);
        return t > 0 ? 1 : t < 0 ? -1 : 0;
    }
    int find_left(int k) {
        int i = root;
        int j = -1;
        while (i) {
            if (i == k || node_cmp(k, i)) {
                i = node[i].son[0];
            } else {
                if (j == -1 || node_cmp(j, i)) {
                    j = i;
                }
                i = node[i].son[1];
            }
        }
        return j;
    }
    int find_right(int k) {
        int i = root;
        int j = -1;
        while (i) {
            if (i == k || node_cmp(i, k)) {
                i = node[i].son[1];
            } else {
                if (j == -1 || node_cmp(i, j)) {
                    j = i;
                }
                i = node[i].son[0];
            }
        }
        return j;
    }
    int find_best(int d) {
        int i = root;
        while (i) {
            if (node[i].lid != -1 && node_check(node[i].lid, i, d) == 1) {
                i = node[i].son[0];
            } else if (node[i].rid != -1 && node_check(i, node[i].rid, d) == -1) {
                i = node[i].son[1];
            } else {
                return i;
            }
        }
        return -1;
    }
    int merge(int i, int j) {
        if (!i || !j) {
            return i + j;
        }
        if (node[i].up > node[j].up) {
            node[i].son[1] = merge(node[i].son[1], j);
            return i;
        } else {
            node[j].son[0] = merge(i, node[j].son[0]);
            return j;
        }
    }
    void erase(int &i, int k) {
        if (i == k) {
            i = merge(node[i].son[0], node[i].son[1]);
            if (node[k].lid != -1) {
                node[node[k].lid].rid = node[k].rid;
            }
            if (node[k].rid != -1) {
                node[node[k].rid].lid = node[k].lid;
            }
            return;
        }
        int c = node_cmp(i, k);
        erase(node[i].son[c], k);
    }
    void rotate(int &i, int c) {
        int j = node[i].son[c];
        node[i].son[c] = node[j].son[!c];
        node[j].son[!c] = i;
        i = j;
    }
    void _insert(int &i, int k) {
        if (i == 0) {
            i = k;
            node[i].up = rand();
            return;
        }
        int c = node_cmp(i, k);
        _insert(node[i].son[c], k);
        if (node[i].up < node[node[i].son[c]].up) {
            rotate(i, c);
        }
    }
    void insert(int k) {
        _insert(root, k);
        node[k].lid = find_left(k);
        if (node[k].lid != -1) {
            node[node[k].lid].rid = k;
        }
        node[k].rid = find_right(k);
        if (node[k].rid != -1) {
            node[node[k].rid].lid = k;
        }
        while (true) {
            int k1 = node[k].lid;
            int k2 = k1 == -1 ? -1 : node[k1].lid;
            if (k2 == -1 || node_corss(k2, k1, k) < 0) {
                break;
            }
            erase(root, k1);
        }
        while (true) {
            int k1 = node[k].rid;
            int k2 = k1 == -1 ? -1 : node[k1].rid;
            if (k2 == -1 || node_corss(k, k1, k2) < 0) {
                break;
            }
            erase(root, k1);
        }
        int k1 = node[k].lid;
        int k2 = node[k].rid;
        if (k1 != -1 && k2 != -1 && node_corss(k1, k, k2) >= 0) {
            erase(root, k);
        }
    }
};
Treap tr;

int main() {
    N = read_int();
    C = read_int();
    D = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].d = read_int();
        a[i].p = read_int();
        a[i].r = read_int();
        a[i].g = read_int();
    }
    N ++;
    a[N].d = D + 1;
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        f[i] = C;
        int j = tr.find_best(a[i].d);
        if (j != -1) {
            f[i] = max(f[i], u[j] - v[j] * a[i].d);
        }
        if (f[i] >= a[i].p) {
            u[i] = f[i] - a[i].p + a[i].r - (a[i].d + 1ll) * a[i].g;
            v[i] = -a[i].g;
            tr.insert(i);
        }
    }
    printf("%lld\n", f[N]);
    return 0;
}