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

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const int P = 998244353;

int N, Q, qres;
set<pair<int,int>> pos[MAX_N];

struct {
    int sum, lzm, lza;
    inline void modify(int len, int mm, int ma) {
        sum = (1ll * sum * mm + 1ll * len * ma) % P;
        lzm = 1ll * lzm * mm % P;
        lza = (1ll * lza * mm + ma) % P;
    }
} node[MAX_SEG];

void segment_pushdown(int i, int l, int r) {
    int mid = l + r >> 1;
    node[i << 1].modify(mid - l + 1, node[i].lzm, node[i].lza);
    node[i << 1 | 1].modify(r - mid, node[i].lzm, node[i].lza);
    node[i].lzm = 1, node[i].lza = 0;
}
void segment_build(int i, int l, int r) {
    node[i].lzm = 1;
    if (l < r) {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, int mm, int ma) {
    if (ml <= l && r <= mr) {
        node[i].modify(r - l + 1, mm, ma);
        return;
    }
    segment_pushdown(i, l, r);
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mm, ma);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mm, ma);
    }
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
    node[i].sum -= node[i].sum >= P ? P : 0;
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres += node[i].sum, qres -= qres >= P ? P : 0;
        return;
    }
    segment_pushdown(i, l, r);
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

void split(int x, int y) {
    auto &p = pos[x];
    auto it = p.lower_bound(make_pair(y, 0));
    if (it != p.end() && it->first > y && it->second <= y) {
        p.insert(make_pair(y, it->second));
        p.insert(make_pair(it->first, y + 1));
        p.erase(it);
    }
}

int main() {
    N = read_int(), Q = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= Q; i ++) {
        int op = read_int(), l = read_int(), r = read_int();
        if (op == 1) {
            int x = read_int();
            segment_modify(1, 1, N, l, r, 1, 1);
            split(x, l - 1), split(x, r);
            auto &p = pos[x];
            auto it = p.lower_bound(make_pair(l, 0));
            while (it != p.end() && it->first <= r) {
                segment_modify(1, 1, N, it->second, it->first, 2, P - 2);
                p.erase(it);
                it = p.lower_bound(make_pair(l, 0));
            }
            p.insert(make_pair(r, l));
        } else {
            qres = 0;
            segment_query(1, 1, N, l, r);
            printf("%d\n", qres);
        }
    }
    return 0;
}