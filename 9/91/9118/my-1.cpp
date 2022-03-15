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
inline void write_int(i64 x) {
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

const int MAX_N = 500000 + 5;
const int Bs = 900;

int N, M;
int a[MAX_N], p[MAX_N];
struct Query {
    int l, r, bl, id;
    inline bool operator < (const Query &t) const {
        if (bl != t.bl) return bl < t.bl;
        return r > t.r;
    }
} q[MAX_N];
i64 qans[MAX_N];

namespace Block {
    int bl = -1, l, r, l_back;
    int pl[MAX_N], pr[MAX_N];
    i64 ans, ans_back;
    void init(int bl_, int r_) {
        if (bl == bl_) return;
        bl = bl_;
        l = bl * Bs + 1;
        r = r_;
        ans = 0;
        int k = 0;
        for (int i = 1; i <= N; i ++) {
            if (l <= p[i] && p[i] <= r) {
                if (k) pr[k] = p[i], ans += abs(p[i] - k);
                pl[p[i]] = k, k = p[i];
            }
        }
        pr[k] = 0;
    }
    void real_move(int r_) {
        for (; r > r_; r --) {
            int i = pl[r], j = pr[r];
            if (i) pr[i] = j, ans -= r - i;
            if (j) pl[j] = i, ans -= r - j;
            if (i && j) ans += abs(i - j);
        }
    }
    void fake_move(int l_) {
        l_back = l, ans_back = ans;
        for (; l < l_; l ++) {
            int i = pl[l], j = pr[l];
            if (i) pr[i] = j, ans -= i - l;
            if (j) pl[j] = i, ans -= j - l;
            if (i && j) ans += abs(i - j);
        }
    }
    void back_move() {
        for (int k = l - 1; k >= l_back; k --) {
            int i = pl[k], j = pr[k];
            if (i) pr[i] = k;
            if (j) pl[j] = k;
        }
        ans = ans_back, l = l_back;
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        p[a[i] = read_int()] = i;
    }
    for (int i = 1; i <= M; i ++) {
        q[i].l = read_int(), q[i].r = read_int();
        q[i].id = i;
        q[i].bl = (q[i].l - 1) / Bs;
    }
    sort(q + 1, q + 1 + M);
    for (int i = 1; i <= M; i ++) {
        Block::init(q[i].bl, q[i].r);
        Block::real_move(q[i].r);
        Block::fake_move(q[i].l);
        qans[q[i].id] = Block::ans;
        Block::back_move();
    }
    for (int i = 1; i <= M; i ++) {
        write_int(qans[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}