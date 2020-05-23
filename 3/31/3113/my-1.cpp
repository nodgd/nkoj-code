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

const int MAX_N = 500000 + 5;
const int MAX_SEG = 1 << 20 | 5;
const int MAX_K = 50 + 5;

int N, M, K, Q;
int ex[MAX_N], ey[MAX_N], eq[MAX_N];
int qe[MAX_N], qt[MAX_N];
char ec[MAX_N], qc[MAX_N], ans[MAX_N];
vector<int> seg[MAX_SEG];

struct UnionSet {
    int fath[MAX_N], size[MAX_N];
    char dis[MAX_N];
    stack<int> s;
    void init() {
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
            dis[i] = 0;
            size[i] = 1;
        }
    }
    void get_fath(int &x, int &d) {
        while (x != fath[x]) {
            d ^= dis[x];
            x = fath[x];
        }
    }
    bool merge(int &x, int &y) {
        int fx = x, dx = 0, fy = y, dy = 0;
        get_fath(fx, dx);
        get_fath(fy, dy);
        if (fx != fy) {
            if (size[fx] > size[fy]) {
                swap(fx, fy);
                swap(x, y);
            }
            fath[fx] = fy;
            dis[fx] = dx ^ dy ^ 1;
            size[fy] += size[fx];
            s.push(fx);
        } else if (dx ^ dy ^ 1) {
            return false;
        }
        return true;
    }
    void back_to(int sz) {
        while (s.size() > sz) {
            int x = s.top();
            s.pop();
            size[fath[x]] -= size[x];
            fath[x] = x;
            dis[x] = 0;
        }
    }
} U[MAX_K];

void segment_insert(int i, int l, int r, int ql, int qr, int qe) {
    if (ql <= l && r <= qr) {
        seg[i].push_back(qe);
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_insert(i << 1, l, mid, ql, qr, qe);
    }
    if (mid + 1 <= qr) {
        segment_insert(i << 1 | 1, mid + 1, r, ql, qr, qe);
    }
}
void segment_solve(int i, int l, int r, int d) {
    static int ssz[20][MAX_K];
    for (int i = 1; i <= K; i ++) {
        ssz[d][i] = U[i].s.size();
    }
    for (int e: seg[i]) {
        if (ec[e]) {
            U[ec[e]].merge(ex[e], ey[e]);
        }
    }
    if (l == r) {
        int e = qe[l], c = qc[l];
        ans[l] = U[c].merge(ex[e], ey[e]);
        ec[e] = ans[l] ? c : ec[e];
    } else {
        int mid = l + r >> 1;
        segment_solve(i << 1, l, mid, d + 1);
        segment_solve(i << 1 | 1, mid + 1, r, d + 1);
    }
    for (int i = 1; i <= K; i ++) {
        U[i].back_to(ssz[d][i]);
    }
}

int main() {
    N = read_int();
    M = read_int();
    K = read_int();
    Q = read_int();
    for (int i = 1; i <= K; i ++) {
        U[i].init();
    }
    for (int i = 1; i <= M; i ++) {
        ex[i] = read_int();
        ey[i] = read_int();
        eq[i] = Q;
    }
    for (int i = 1; i <= Q; i ++) {
        qe[i] = read_int();
        qc[i] = read_int();
    }
    for (int i = Q; i >= 1; i --) {
        qt[i] = eq[qe[i]];
        eq[qe[i]] = i - 1;
        if (i + 1 <= qt[i]) {
            segment_insert(1, 1, Q, i + 1, qt[i], qe[i]);
        }
    }
    segment_solve(1, 1, Q, 0);
    for (int i = 1; i <= Q; i ++) {
        printf(ans[i] ? "YES\n" : "NO\n");
    }
    return 0;
}