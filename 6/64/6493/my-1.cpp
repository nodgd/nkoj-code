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

const int MAX_N = 200000 + 15;
const int Bs = 377;

int N, M, A;
int a[MAX_N];

struct Query {
    int l, r, id, bl;
    inline bool operator < (const Query &t) const {
        if (bl != t.bl) {
            return bl < t.bl;
        } else {
            return r > t.r;
        }
    }
};

Query q[MAX_N];
int qans[MAX_N][2];

struct DataStructure {
    int l, r, res[2];
    int cnt[MAX_N];
    void real_reduce(int ql, int qr) {
        if (l == ql) {
            while (r > qr) {
                int x = a[r --];
                if (! -- cnt[x]) {
                    if (x < res[0]) {
                        res[1] = res[0];
                        res[0] = x;
                    } else if (x < res[1]) {
                        res[1] = x;
                    }
                }
            }
        } else {
            for (int x = 1; x <= A; x ++) {
                cnt[x] = 0;
            }
            for (int i = ql; i <= qr; i ++) {
                cnt[a[i]] ++;
            }
            for (res[0] = 1; cnt[res[0]]; res[0] ++);
            for (res[1] = res[0] + 1; cnt[res[1]]; res[1] ++);
            l = ql;
            r = qr;
        }
    }
    void fake_reduce(int ql, int qr, int ans[]) {
        ans[0] = res[0];
        ans[1] = res[1];
        for (int i = l; i < ql; i ++) {
            int x = a[i];
            if (! -- cnt[x]) {
                if (x < ans[0]) {
                    ans[1] = ans[0];
                    ans[0] = x;
                } else if (x < ans[1]) {
                    ans[1] = x;
                }
            }
        }
        for (int i = l; i < ql; i ++) {
            cnt[a[i]] ++;
        }
    }
};

DataStructure ds;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = A < a[i] ? a[i] : A;
    }
    A += 2;
    for (int i = 1; i <= M; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].id = i;
        q[i].bl = (q[i].l - 1) / Bs;
    }
    sort(q + 1, q + 1 + M);
    for (int i = 1; i <= M; i ++) {
        int l = q[i].bl * Bs + 1;
        ds.real_reduce(l, q[i].r);
        ds.fake_reduce(q[i].l, q[i].r, qans[q[i].id]);
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d %d\n", qans[i][0], qans[i][1]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}