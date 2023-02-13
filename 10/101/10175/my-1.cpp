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
const int MAX_N = 50000 + 5;
const int MAX_Q = 500000 + 5;

int N, M, Q;
struct Both {
    int l1, r1, l2, r2;
    i64 x;
} mdf[MAX_N], qry[MAX_Q];
int nx, vx[MAX_N], ny, vy[MAX_N << 1];

#define mid (l + r >> 1)



void solve_one(int xm, int xd, vector<int> &m, vector<int> &q) {
    ny = 0;
    for (int i: m) {
        vy[++ ny] = mdf[i].l2;
        vy[++ ny] = mdf[i].r2;
    }
    sort(vy + 1, vy + 1 + ny);
    ny = unique(vy + 1, vy + 1 + ny) - vy - 1;
    for (int i: m) {
        
    }

    
}
void solve_conq(int l, int r, vector<int> &m, vector<int> &q) {
    if (m.empty() || q.empty()) return;
    if (l == r) {
        solve_one(l, 1, m, q);
    } else {
        vector<int> ml, mu, md, mr, ql, qu, qd, qr;
        for (int i: m) {
            if (mdf[i].r1 <= mid) ml.push_back(i);
            else if (mdf[i].l1 > mid) mr.push_back(i);
            else {
                if (mdf[i].l1 <= mid) md.push_back(i);
                if (mdf[i].r1 > mid) mu.push_back(i);
            }
        }
        for (int i: q) {
            if (qry[i].r1 <= mid) ql.push_back(i);
            else if (qry[i].l1 > mid) qr.push_back(i);
            else {
                if (qry[i].l1 <= mid) qd.push_back(i);
                if (qry[i].r1 > mid) qu.push_back(i);
            }
        }
        solve_one(mid, -1, m_, q_);
        solve_one(mid + 1, 1, m_, q_);
        solve_conq(l, mid, ml, ql);
        solve_conq(mid + 1, r, mr, qr);
    }
}

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    vector<int> m, q;
    for (int i = 1; i <= M; i ++) {
        mdf[i].l1 = read_int();
        mdf[i].l2 = read_int();
        mdf[i].r1 = read_int();
        mdf[i].r2 = read_int();
        mdf[i].x = read_int();
        m.insert(i);
    }
    for (int i = 1; i <= Q; i ++) {
        qry[i].l1 = read_int();
        qry[i].l2 = read_int();
        qry[i].r1 = read_int();
        qry[i].r2 = read_int();
        q.insert(i);
    }
    solve_conq(1, N, m, q);
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", qry[i].x);
    }
    return 0;
}