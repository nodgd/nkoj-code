#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

////////////////////////////////////////////////////////////////

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline u32 read_u32() {
    u32 x = 0;
    char ch = read_char();
    for (; ch < '0' || ch > '9'; ch = read_char());
    for (; ch >= '0' && ch <= '9'; ch = read_char()) x = x * 10 + (ch - '0');
    return x;
}
char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout), wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) write_flush();
}
inline void write_u32(u32 x) {
    if (x == 0) write_char('0');
    static char b[32], i;
    for (i = 1; x; x /= 10, i ++) b[i] = x % 10 + '0';
    for (i --; i; i --) write_char(b[i]);
}

////////////////////////////////////////////////////////////////

const int MAX_Q = 100000 + 5;

int Q;
u32 ans[MAX_Q];
pair<u32,int> n[MAX_Q];

u32 get_inv(u32 a) {
    u32 b = 0x7fffffff, c = 1u;
    for (; b; b >>= 1) {
        if (b & 1) c *= a;
        a *= a;
    }
    return c;
}

int main() {
    Q = read_u32();
    for (int i = 1; i <= Q; i ++) {
        u32 t = read_u32();
        if (t <= 0x7fffffffu) {
            n[i] = make_pair(t, i);
        } else if (t == 0xffffffffu) {
            n[i] = make_pair(1, i);
        } else {
            n[i] = make_pair(-t - 2, -i);
        }
    }
    sort(n + 1, n + 1 + Q);
    u32 N = 1, Ans = 1;
    for (int i = 1; i <= Q; i ++) {
        if (1) {
            u32 l = N, r = n[i].first;
            u32 m = r - l & ~15, r16 = l + m;
            while (l != r16) {
                Ans *= l + 2;
                Ans *= l + 4;
                Ans *= l + 6;
                Ans *= l + 8;
                Ans *= l + 10;
                Ans *= l + 12;
                Ans *= l + 14;
                Ans *= l + 16;
                l += 16;
            }
            while (l != r) {
                l += 2;
                Ans *= l;
            }
            N = r;
        }
        if (1) {
            u32 f = n[i].first;
            int s = n[i].second;
            u32 t = Ans;
            if (s < 0) t = get_inv(f & 2 ? t : -t);
            ans[s > 0 ? s : -s] = t;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        write_u32(ans[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%u\n", clock());
    return 0;
}