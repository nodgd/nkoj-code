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

const int MAX_N = 100000 + 5;

int N, M, Q;
int fath[MAX_N], siz[MAX_N];
int ex[MAX_N], ey[MAX_N], e_now;
int qx[MAX_N], qy[MAX_N], qz[MAX_N];
int qi[MAX_N], qi_[MAX_N], qans[MAX_N];
struct Node {
    int el, er, ql, qr;
};
queue<Node> q;

int get_fath(int u) {
    return fath[u] == u ? u : fath[u] = get_fath(fath[u]);
}
void merge(int u, int v) {
    u = get_fath(u);
    v = get_fath(v);
    if (u == v) return;
    fath[u] = v;
    siz[v] += siz[u];
}
void reset() {
    for (int i = 1; i <= N; i ++) {
        fath[i] = i, siz[i] = 1;
    }
    e_now = 1;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        ex[i] = read_int();
        ey[i] = read_int();
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        qx[i] = read_int();
        qy[i] = read_int();
        qz[i] = read_int();
        qi[i] = i;
    }
    q.push((Node) {1, M, 1, Q});
    while (!q.empty()) {
        Node p = q.front();
        q.pop();
        if (p.el == p.er) {
            for (int i = p.ql; i <= p.qr; i ++) {
                qans[qi[i]] = p.el;
            }
        } else {
            int mid = p.el + p.er >> 1;
            if (e_now == 0 || e_now > mid) reset();
            for (; e_now <= mid; e_now ++) {
                merge(ex[e_now], ey[e_now]);
            }
            int j = p.ql, k = p.qr;
            for (int i = p.ql; i <= p.qr; i ++) {
                int x = get_fath(qx[qi[i]]), y = get_fath(qy[qi[i]]);
                int s = x == y ? siz[x] : siz[x] + siz[y];
                qi_[s >= qz[qi[i]] ? j ++ : k --] = qi[i];
            }
            for (int i = p.ql; i <= p.qr; i ++) {
                qi[i] = qi_[i];
            }
            if (j > p.ql) q.push((Node) {p.el, mid, p.ql, j - 1});
            if (k < p.qr) q.push((Node) {mid + 1, p.er, k + 1, p.qr});
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}