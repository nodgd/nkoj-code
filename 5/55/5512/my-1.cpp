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
const int Bs = 233;

int N, Q, A;
int a[MAX_N], aa[MAX_N];

struct Query {
    int l, r, id, bl;
    inline bool operator < (const Query &b) const {
        if (bl == b.bl) {
            return r < b.r;
        } else {
            return bl < b.bl;
        }
    }
};

Query q[MAX_N];
i64 qans[MAX_N];

struct DataStructure {
    i64 res;
    int l, r;
    int cnt[MAX_N];
    
    void clear() {
        res = 0;
        for (int i = 1; i <= A; i ++) {
            cnt[i] = 0;
        }
    }
    i64 dont_expend(int ql, int qr) {
        static int c[MAX_N];
        i64 res = 0;
        for (int i = ql; i <= qr; i ++) {
            int x = a[i];
            i64 t = 1ll * ++ c[x] * aa[x];
            res = res < t ? t : res;
        }
        for (int i = ql; i <= qr; i ++) {
            c[a[i]] = 0;
        }
        return res;
    }
    void real_expend(int ql, int qr) {
        if (ql != l) {
            clear();
            l = ql;
            r = ql - 1;
        }
        while (r < qr) {
            int x = a[++ r];
            i64 t = 1ll * ++ cnt[x] * aa[x];
            res = res < t ? t : res;
        }
    }
    i64 fake_expend(int ql) {
        i64 ans = res;
        for (int i = l - 1; i >= ql; i --) {
            int x = a[i];
            i64 t = 1ll * ++ cnt[x] * aa[x];
            ans = ans < t ? t : ans;
        }
        for (int i = l - 1; i >= ql; i --) {
            cnt[a[i]] --;
        }
        return ans;
    }
};
DataStructure ds;

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        aa[i] = a[i];
    }
    sort(aa + 1, aa + 1 + N);
    A = unique(aa + 1, aa + 1 + N) - aa - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(aa + 1, aa + 1 + A, a[i]) - aa;
    }
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].id = i;
        q[i].bl = (q[i].l - 1) / Bs;
    }
    sort(q + 1, q + 1 + Q);
    for (int i = 1; i <= Q; i ++) {
        int l = q[i].l, r = q[i].r;
        int ll = min(N, (q[i].bl + 1) * Bs);
        if (r < ll) {
            qans[q[i].id] = ds.dont_expend(l, r);
        } else {
            ds.real_expend(ll, r);
            qans[q[i].id] = ds.fake_expend(l);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", qans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;   
}