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

typedef unsigned int u32;
u32 N, F0 = 0, F1 = 0;
map<u32, u32> se;

void modify(u32 l, u32 r, int op) {
    u32 f0 = 1, f1 = 0, cli = 0, cri = 0;
    for (int i = 31; i >= 0; i --) {
        u32 tf0 = f0 + f1, tf1 = f0 + f1;
        if (l >> i & 1) (cli ? tf1 : tf0) --;
        if (~r >> i & 1) (cri ? tf0 : tf1) --;
        f0 = tf0, f1 = tf1;
        cli ^= l >> i & 1;
        cri ^= r >> i & 1;
    }
    F0 += f0 * op, F1 += f1 * op;
}

int main() {
    for (N = read_int(); N --; ) {
        u32 l = read_int(), r = read_int();
        auto ite = se.lower_bound(l);
        while (ite != se.end() && ite->first <= r) {
            r = max(r, ite->second);
            modify(ite->first, ite->second, -1);
            se.erase(ite), ite = se.lower_bound(l);
        }
        ite = se.empty() ? se.end() : -- se.lower_bound(l);
        while (ite != se.end() && ite->first < l && ite->second >= l) {
            l = min(l, ite->first), r = max(r, ite->second);
            modify(ite->first, ite->second, -1);
            se.erase(ite), ite = se.empty() ? se.end() : -- se.lower_bound(l);
        }
        modify(l, r, 1), se[l] = r;
        printf("%llu\n", 1ull * F0 * F1);
    }
    return 0;
}