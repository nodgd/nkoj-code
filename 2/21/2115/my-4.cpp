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
inline void read_string(char* s) {
    *s = read_char();
    while (*s <= ' ') {
        *s = read_char();
    }
    while (*s > ' ') {
        *++ s = read_char();
    }
}

const int MAX_N = 300000 + 5;

int N, Q, Lazy;
int val[MAX_N];

class UnionSet {
public:
    int fath[MAX_N], lazy[MAX_N];
    int get_fath(int i) {
        if (fath[i] == 0) {
            return i;
        }
        int f = fath[i];
        fath[i] = get_fath(fath[i]);
        if (fath[f] != 0) {
            lazy[i] += lazy[f];
        }
        return fath[i];
    }
    int get_lazy(int i) {
        if (fath[i] == 0) {
            return lazy[i];
        }
        int j = get_fath(i);
        return lazy[i] + lazy[j];
    }
} uni;

int total_node;
struct Node {
    int val, id, lazy, ls, rs, dis;
} node[MAX_N * 4];
class LeftistTree {
private:
    int ra, rb;
    inline void pushdown(int i) {
        int lz = node[i].lazy;
        node[i].lazy = 0;
        if (node[i].ls) {
            node[node[i].ls].val += lz;
            node[node[i].ls].lazy += lz;
        }
        if (node[i].rs) {
            node[node[i].rs].val += lz;
            node[node[i].rs].lazy += lz;
        }
    }
    int merge(int i, int j) {
        if (!i || !j) {
            return i + j;
        }
        if (node[i].val < node[j].val) {
            swap(i, j);
        }
        pushdown(i);
        node[i].rs = merge(node[i].rs, j);
        if (node[node[i].ls].dis < node[node[i].rs].dis) {
            swap(node[i].ls, node[i].rs);
        }
        node[i].dis = node[node[i].rs].dis + 1;
        return i;
    }
    static inline int new_node(int i) {
        int j = ++ total_node;
        node[j].val = val[i] + uni.get_lazy(i);
        node[j].id = i;
        node[j].dis = 1;
        return j;
    }
public:
    void insert(int i) {
        ra = merge(ra, new_node(i));
    }
    void erase(int i) {
        rb = merge(rb, new_node(i));
    }
    void lazy_add(int v) {
        if (ra) {
            node[ra].val += v;
            node[ra].lazy += v;
        }
        if (rb) {
            node[rb].val += v;
            node[rb].lazy += v;
        }
    }
    int get_top_id() {
        while (rb && node[ra].id == node[rb].id && node[ra].val == node[rb].val) {
            pushdown(ra);
            ra = merge(node[ra].ls, node[ra].rs);
            pushdown(rb);
            rb = merge(node[rb].ls, node[rb].rs);
        }
        return node[ra].id;
    }
    void join(LeftistTree &h) {
        ra = merge(ra, h.ra);
        rb = merge(rb, h.rb);
    }
} loc[MAX_N];

class Heap {
private:
    int n, hv[MAX_N], hi[MAX_N], pos[MAX_N];
    void shift_up(int i) {
        int j = i >> 1, tv = hv[i], ti = hi[i];
        while (j >= 1) {
            if (tv > hv[j]) {
                hv[i] = hv[j];
                hi[i] = hi[j];
                pos[hi[i]] = i;
                i = j;
                j = i >> 1;
            } else {
                break;
            }
        }
        hv[i] = tv;
        hi[i] = ti;
        pos[ti] = i;
    }
    void shift_down(int i) {
        int j = i << 1, tv = hv[i], ti = hi[i];
        while (j <= n) {
            if (j < n && hv[j] < hv[j + 1]) {
                j ++;
            }
            if (tv < hv[j]) {
                hv[i] = hv[j];
                hi[i] = hi[j];
                pos[hi[i]] = i;
                i = j;
                j = i << 1;
            } else {
                break;
            }
        }
        hv[i] = tv;
        hi[i] = ti;
        pos[ti] = i;
    }
public:
    void insert(int i) {
        hv[++ n] = val[i] + uni.get_lazy(i);
        hi[n] = i;
        pos[i] = n;
        shift_up(n);
    }
    void erase(int i) {
        int p = pos[i];
        hv[p] = hv[n];
        hi[p] = hi[n];
        pos[hi[p]] = p;
        hv[n] = 0;
        hi[n] = 0;
        pos[i] = 0;
        if (p <= --n) {
            shift_up(p);
            shift_down(p);
        }
    }
    void update(int i) {
        int p = pos[i];
        hv[p] = val[i] + uni.get_lazy(i);
        shift_up(p);
        shift_down(p);
    }
    int get_top_val() {
        return hv[1];
    }
} glo;

void operation_U() {
    int i = read_int();
    int j = read_int();
    i = uni.get_fath(i);
    j = uni.get_fath(j);
    if (i != j) {
        int ti = loc[i].get_top_id();
        int tj = loc[j].get_top_id();
        loc[i].join(loc[j]);
        int t = loc[i].get_top_id();
        glo.erase(t == ti ? tj : ti);
        uni.lazy[j] -= uni.lazy[i];
        uni.fath[j] = i;
    }
}
void operation_A1() {
    int i = read_int();
    int v = read_int();
    int j = uni.get_fath(i);
    int t0 = loc[j].get_top_id();
    loc[j].erase(i);
    val[i] += v;
    loc[j].insert(i);
    int t1 = loc[j].get_top_id();
    if (t0 != t1) {
        glo.erase(t0);
        glo.insert(t1);
    } else if (t0 == i) {
        glo.update(t0);
    }
}
void operation_A2() {
    int i = read_int();
    int v = read_int();
    i = uni.get_fath(i);
    uni.lazy[i] += v;
    loc[i].lazy_add(v);
    glo.update(loc[i].get_top_id());
}
void operation_A3() {
    int v = read_int();
    Lazy += v;
}
void operation_F1() {
    int i = read_int();
    int j = uni.get_fath(i);
    int v = val[i] + uni.get_lazy(i) + Lazy;
    printf("%d\n", v);
}
void operation_F2() {
    int i = read_int();
    i = uni.get_fath(i);
    int t = loc[i].get_top_id();
    int v = val[t] + uni.get_lazy(t) + Lazy;
    printf("%d\n", v);
}
void operation_F3() {
    int v = glo.get_top_val() + Lazy;
    printf("%d\n", v);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int();
        loc[i].insert(i);
        glo.insert(i);
    }
    Q = read_int();
    while (Q --) {
        char op[5];
        read_string(op);
        if (op[0] == 'U') {
            operation_U();
        } else if (op[0] == 'A' && op[1] == '1') {
            operation_A1();
        } else if (op[0] == 'A' && op[1] == '2') {
            operation_A2();
        } else if (op[0] == 'A' && op[1] == '3') {
            operation_A3();
        } else if (op[0] == 'F' && op[1] == '1') {
            operation_F1();
        } else if (op[0] == 'F' && op[1] == '2') {
            operation_F2();
        } else if (op[0] == 'F' && op[1] == '3') {
            operation_F3();
        }
    }
    return 0;
}