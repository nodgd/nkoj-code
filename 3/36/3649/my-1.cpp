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

const int MAX_N = 500000 + 5;
const int MAX_K = 31 + 5;
const int P = 19260817;

struct HashMap {
    struct HashNode {
        int val, cnt, next;
    } node[MAX_N];
    int hlast[P + 5], total;

    int& operator [] (int x) {
        int xh = x * 1234ll % P;
        for (int i = hlast[xh]; i; i = node[i].next) {
            if (x == node[i].val) {
                return node[i].cnt;
            }
        }
        node[++ total].val = x;
        node[total].next = hlast[xh];
        hlast[xh] = total;
        return node[total].cnt;
    }
    void clear() {
        for (int i = 1; i <= total; i ++) {
            hlast[node[i].val * 1234ll % P] = 0;
            node[i] = node[0];
        }
        total = 0;
    }
} mp;

int N, K, k, ans;
struct Option {
    int ty, val, next, ans;
} q[MAX_N];

struct LinearBase {
    int bv[MAX_K], bt[MAX_K];
    void push(int v, int t) {
        for (int i = K; i >= k; i --) {
            if (v >> i & 1) {
                if (!bv[i]) {
                    bv[i] = v, bt[i] = t;
                    break;
                } else {
                    if (bt[i] < t) {
                        swap(bv[i], v), swap(bt[i], t);
                    }
                    v ^= bv[i];
                }
            }
        }
    }
    int query(int t) {
        int v = 0;
        for (int i = K; i >= k; i --) {
            if (bt[i] >= t) {
                v = max(v, v ^ bv[i]);
            }
        }
        return v;
    }
    void clear() {
        for (int i = K; i >= k; i --) {
            bv[i] = bt[i] = 0;
        }
    }
} lin;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        q[i].ty = read_int();
        int v = q[i].val = read_int();
        for (; 1ll << K <= v; K ++);
    }
    for (k = K; k >= 0; k --) {
        ans = 0;
        for (int i = N; i >= 1; i --) {
            int &pos = mp[q[i].val >> k + 1];
            q[i].next = pos ? pos : N + 1;
            if (q[i].ty == 2) pos = i - 1;
        }
        mp.clear();
        for (int i = 1; i <= N; i ++) {
            q[i].val ^= ans;
            int &cnt = mp[q[i].val >> k];
            if (q[i].ty == 1 && ++ cnt == 1) {
                lin.push(q[i].val, q[i].next);
            } else if (q[i].ty == 2) {
                if (-- cnt > 0) {
                    lin.push(q[i].val, q[i].next);
                }
                if (mp[q[i].val >> k ^ 1]) {
                    lin.push(q[i].val ^ 1 << k, q[i].next);
                }
            }
            ans = lin.query(i);
            ans &= 1 << k;
            q[i].ans |= ans;
        }
        mp.clear(), lin.clear();
    }
    for (int i = 1; i <= N; i ++) {
        write_int(q[i].ans), write_char('\n');
    }
    write_flush();
    return 0;
}