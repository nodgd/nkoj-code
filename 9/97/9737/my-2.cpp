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
inline void write_int(int x) {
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

typedef long long i64;
const int MAX_N = 100000 + 5;
const int Bs = 233;

int N, Q, Bn;
int a[MAX_N], qans[MAX_N];
struct Query {
    int l, r, p, id, bl;
    bool operator < (const Query &t) const {
        if (bl != t.bl) return bl < t.bl;
        if (r != t.r) return bl & 1 ^ r < t.r;
        if (l != t.l) return r & 1 ^ l < t.l;
        return false;
    }
} q[MAX_N];

struct DataStructure {
    int l, r;
    int cnt[MAX_N], vc[MAX_N], vl[MAX_N], vr[MAX_N];
    i64 sc[MAX_N];
    void init() {
        l = r = 1;
        cnt[a[1]] = 1;
        sc[1] = a[1];
        vc[1] = 1;
        vl[0] = vr[0] = 1;
    }
    void push(int x) {
        int c = cnt[x] ++;
        sc[c] -= x, sc[c + 1] += x;
        if (++ vc[c + 1] == 1) {
            vl[vr[c]] = c + 1;
            vr[c + 1] = vr[c];
            vl[c + 1] = c;
            vr[c] = c + 1;
        }
        if (-- vc[c] == 0) {
            vr[vl[c]] = vr[c];
            vl[vr[c]] = vl[c];
        }
    }
    void pop(int x) {
        int c = cnt[x] --;
        sc[c] -= x, sc[c - 1] += x;
        if (++ vc[c - 1] == 1) {
            vr[vl[c]] = c - 1;
            vl[c - 1] = vl[c];
            vr[c - 1] = c;
            vl[c] = c - 1;
        }
        if (-- vc[c] == 0) {
            vr[vl[c]] = vr[c];
            vl[vr[c]] = vl[c];
        }
    }
    void move_to(int ql, int qr) {
        for (; l > ql; push(a[-- l]));
        for (; r < qr; push(a[++ r]));
        for (; l < ql; pop(a[l ++]));
        for (; r > qr; pop(a[r --]));
    }
    int query(int p) {
        int len = r - l + 1, ans = 0, now = 0;
        i64 sum = 0, now_pw = 1;
        auto inc = [&] (int k) -> void {
            now += k;
            now_pw = (now_pw << k % 32) % p;
            if (k < 32) return;
            int a = (1ll << 32) % p, b = k / 32;
            for (; b; b >>= 1) {
                if (b & 1) {
                    now_pw = now_pw * a % p;
                }
                a = 1ll * a * a % p;
            }
        };
        for (int c = vl[0]; c != 0; c = vl[c]) {
            inc(len - c - now);
            sum += sc[c];
            ans = (ans + sc[c] % p * now_pw) % p;
        }
        inc(len - now);
        ans = (sum % p * now_pw + p - ans) % p;
        return ans;
    }
} ds;

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].p = read_int();
        q[i].id = i;
        q[i].bl = (q[i].l - 1) / Bs;
    }
    sort(q + 1, q + 1 + Q);
    ds.init();
    for (int i = 1; i <= Q; i ++) {
        ds.move_to(q[i].l, q[i].r);
        qans[q[i].id] = ds.query(q[i].p);
    }
    for (int i = 1; i <= Q; i ++) {
        write_int(qans[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}