#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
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
inline void write_i64(i64 x) {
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

const int MAX_N = 100000 + 5;

int N;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int a[MAX_N], b[MAX_N];
i64 f[MAX_N];

bool cmp_pos(int i, int j) {
    if (b[i] != b[j]) return b[i] < b[j];
    if (f[i] != f[j]) return f[i] < f[j];
    return i < j;
}
i64 cross(int i, int j, int k) {
    return (b[j] - b[i]) * (f[k] - f[i]) - (b[k] - b[i]) * (f[j] - f[i]);
}

struct TreapNode {
    int son[2], up, l, r;
} node[MAX_N];
struct Treap {
    int root, cnt;
    int find_prev(int k) {
        int i = root, res = 0;
        while (i) {
            if (cmp_pos(k, i) || k == i) {
                i = node[i].son[0];
            } else {
                res = i;
                i = node[i].son[1];
            }
        }
        return res;
    }
    int find_next(int k) {
        int i = root, res = 0;
        while (i) {
            if (cmp_pos(i, k) || i == k) {
                i = node[i].son[1];
            } else {
                res = i;
                i = node[i].son[0];
            }
        }
        return res;
    }
    int merge(int i, int j) {
        if (!i || !j) return i + j;
        if (node[i].up > node[j].up) {
            node[i].son[1] = merge(node[i].son[1], j);
            return i;
        } else {
            node[j].son[0] = merge(i, node[j].son[0]);
            return j;
        }
    }
    void __erase(int &i, int k) {
        if (i == k) {
            i = merge(node[i].son[0], node[i].son[1]);
            return;
        }
        int c = cmp_pos(i, k);
        __erase(node[i].son[c], k);
    }
    void erase(int k) {
        cnt --;
        if (node[k].l) node[node[k].l].r = node[k].r;
        if (node[k].r) node[node[k].r].l = node[k].l;
        __erase(root, k);
    }
    void rotate(int &i, int c) {
        int j = node[i].son[c];
        node[i].son[c] = node[j].son[c ^ 1];
        node[j].son[c ^ 1] = i;
        i = j;
    }
    void __insert(int &i, int k) {
        if (!i) {
            i = k;
            node[k].up = rand();
            return;
        }
        int c = cmp_pos(i, k);
        __insert(node[i].son[c], k);
        if (node[i].up < node[node[i].son[c]].up) {
            rotate(i, c);
        }
    }
    void maintain(int k) {
        int i, j;
        while (1) {
            i = node[k].l, j = node[i].l;
            if (i && j && cross(j, i, k) <= 0) {
                erase(i);
            } else {
                break;
            }
        }
        while (1) {
            i = node[k].r, j = node[i].r;
            if (i && j && cross(k, i, j) <= 0) {
                erase(i);
            } else {
                break;
            }
        }
        if (1) {
            i = node[k].l, j = node[k].r;
            if (i && j && cross(i, k, j) <= 0) {
                erase(k);
            }
        }
    }
    void insert(int k) {
        __insert(root, k);
        cnt ++;
        node[k].l = find_prev(k);
        if (node[k].l) node[node[k].l].r = k;
        node[k].r = find_next(k);
        if (node[k].r) node[node[k].r].l = k;
        maintain(k);
    }
    void join(Treap &t) {
        if (cnt < t.cnt) swap(*this, t);
        for (int k; k = t.root;) {
            t.erase(k);
            node[k].son[0] = node[k].son[1] = 0;
            node[k].l = node[k].r = 0;
            insert(k);
        }
    }
    i64 query_slope(i64 k) {
        int i = root, l, r;
        while (i) {
            l = node[i].l, r = node[i].r;
            if (l && f[i] - f[l] > k * (b[i] - b[l])) {
                i = node[i].son[0];
            } else if (r && f[r] - f[i] < k * (b[r] - b[i])) {
                i = node[i].son[1];
            } else {
                return f[i] - k * b[i];
            }
        }
        return 0;
    }
} tr[MAX_N];

void dp(int u, int fa) {
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp(v, u);
            tr[u].join(tr[v]);
        }
    }
    f[u] = tr[u].root ? tr[u].query_slope(-a[u]) : 0;
    tr[u].insert(u);
}

int main() {
    srand(12345);
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dp(1, 0);
    for (int i = 1; i <= N; i ++) {
        write_i64(f[i]), write_char('\n');
    }
    write_flush();
    return 0;
}