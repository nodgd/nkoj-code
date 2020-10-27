#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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

const int MAX_N = 5000000 + 5;

int N;
i64 M;
struct Station {
    i64 x, r, v;
    f64 s, t, f;
} a[MAX_N];

inline f64 check_cross(int i, int j, int k) {
    return (a[j].s - a[i].s) * (a[k].t - a[i].t) - (a[k].s - a[i].s) * (a[j].t - a[i].t);
}
inline f64 check_slope(int i, int j, i64 k) {
    return (a[j].t - a[i].t) - k * (a[j].s - a[i].s);
}

struct TreapNode {
    int son[2], up, l, r;
} node[MAX_N];
struct Treap {
    int root;
    void __rotate(int &i, int d) {
        int j = node[i].son[d];
        node[i].son[d] = node[j].son[d ^ 1];
        node[j].son[d ^ 1] = i;
        i = j;
    }
    void __insert(int &i, int k) {
        if (!i) {
            i = k;
            return;
        }
        int d = a[i].s < a[k].s;
        __insert(node[i].son[d], k);
        if (node[i].up < node[node[i].son[d]].up) {
            __rotate(i, d);
        }
    }
    int __get_prev(int k) {
        int i = root, j = 0;
        while (i) {
            if (a[i].s < a[k].s) {
                j = i;
                i = node[i].son[1];
            } else {
                i = node[i].son[0];
            }
        }
        return j;
    }
    int __get_next(int k) {
        int i = root, j = 0;
        while (i) {
            if (a[k].s < a[i].s) {
                j = i;
                i = node[i].son[0];
            } else {
                i = node[i].son[1];
            }
        }
        return j;
    }
    int __merge(int i, int j) {
        if (!i || !j) {
            return i | j;
        } else if (node[i].up > node[j].up) {
            node[i].son[1] = __merge(node[i].son[1], j);
            return i;
        } else {
            node[j].son[0] = __merge(i, node[j].son[0]);
            return j;
        }
    }
    void __erase(int &i, int k) {
        if (i == k) {
            i = __merge(node[i].son[0], node[i].son[1]);
            return;
        }
        int d = a[i].s < a[k].s;
        __erase(node[i].son[d], k);
    }
    void erase(int k) {
        if (node[k].l) {
            node[node[k].l].r = node[k].r;
        }
        if (node[k].r) {
            node[node[k].r].l = node[k].l;
        }
        __erase(root, k);
    }
    void __maintain(int i)  {
        while (1) {
            int j = node[i].l, k = node[j].l;
            if (j && k && check_cross(k, j, i) <= 0) {
                erase(j);
            } else {
                break;
            }
        }
        while (1) {
            int j = node[i].r, k = node[j].r;
            if (j && k && check_cross(i, j, k) <= 0) {
                erase(j);
            } else {
                break;
            }
        }
        if (1) {
            int j = node[i].l, k = node[i].r;
            if (j && k && check_cross(j, i, k) <= 0) {
                erase(i);
            }
        }
    }
    void insert(int k) {
        node[k].up = rand();
        __insert(root, k);
        if (node[k].l = __get_prev(k)) {
            node[node[k].l].r = k;
        }
        if (node[k].r = __get_next(k)) {
            node[node[k].r].l = k;
        }
        __maintain(k);
    }
    int query_slope(i64 k) {
        int i = root;
        while (i) {
            if (node[i].son[1] && check_slope(i, node[i].r, k) <= 0) {
                i = node[i].son[1];
            } else if (node[i].son[0] && check_slope(node[i].l, i, k) >= 0) {
                i = node[i].son[0];
            } else {
                return i;
            }
        }
        return 0;
    }
} tr;

int main() {
    srand(12345);
    N = read_i64();
    M = read_i64();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_i64();
        a[i].r = read_i64();
        assert(a[i].r);
        a[i].s = pow(a[i].r, -0.5) * 0.5;
        a[i].v = read_i64();
        a[i].f = 1e32;
    }
    a[1].f = a[1].v;
    a[1].t = a[1].f - a[1].x * a[1].s;
    tr.insert(1);
    for (int i = 2; i <= N; i ++) {
        int j = tr.query_slope(-a[i].x);
        a[i].f = a[j].f + (a[i].x - a[j].x) * a[j].s + a[i].v;
        a[i].t = a[i].f - a[i].x * a[i].s;
        tr.insert(i);
    }
    f64 ans = 1e32;
    for (int i = 1; i <= N; i ++) {
        if (a[i].x + a[i].r >= M) {
            ans = min(ans, a[i].f);
        }
    }
    printf("%.3lf\n", (double) ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}