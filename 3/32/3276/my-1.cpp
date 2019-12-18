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

typedef pair<int,int> pii;

const int MAX_N = 50000 + 5;
const int Bs = 250;

int N, M;
int a[MAX_N];
pii qans[MAX_N];

struct Query {
    int l, r, id, bl;
    inline bool operator < (const Query &b) const {
        if (bl != b.bl) {
            return bl < b.bl;
        } else {
            return (bl & 1) ^ (r < b.r);
        }
    }
};

Query q[MAX_N];

struct DataStructure {
    int l, r, res;
    int cnt[MAX_N];

    DataStructure() : l(1) {
    }
    inline void push(int x) {
        res += cnt[x] ++;
    }
    inline void pop(int x) {
        res -= -- cnt[x];
    }
};

DataStructure ds;

inline int gcd(int a, int b) {
    while (b) {
        int tmp = a % b;
        a = b;
        b = tmp;
    }
    return a;
}

inline void reduction(pii &p) {
    int d = gcd(p.first, p.second);
    p.first /= d;
    p.second /= d;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        int l = read_int();
        int r = read_int();
        q[i].l = l;
        q[i].r = r;
        q[i].id = i;
        q[i].bl = (l - 1) / Bs;
        qans[i].second = (r - l + 1ll) * (r - l) >> 1;
    }
    sort(q + 1, q + 1 + M);
    for (int i = 1; i <= M; i ++) {
        int l = q[i].l;
        int r = q[i].r;
        while (ds.r < r) {
            ds.push(a[++ ds.r]);
        }
        while (ds.l > l) {
            ds.push(a[-- ds.l]);
        }
        while (ds.l < l) {
            ds.pop(a[ds.l ++]);
        }
        while (ds.r > r) {
            ds.pop(a[ds.r --]);
        }
        qans[q[i].id].first = ds.res;
    }
    for (int i = 1; i <= M; i ++) {
        reduction(qans[i]);
        printf("%d/%d\n", qans[i].first, qans[i].second);
    }
    return 0;
}