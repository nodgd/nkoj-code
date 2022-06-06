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

const int MAX_B = 200000 + 5;
const int MAX_L = 10 + 5;

int T, N, B;
vector<int*> permu[MAX_L];
int gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}
int exgcd(int a, int b, int &x, int &y) {
    if (!b) return x = 1, y = 0, a;
    int d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
int inv(int a, int b) {
    int x, y, d;
    d = exgcd(a, b, x, y);
    if (d != 1) return 0;
    if (x < 0) x += b / d;
    return x;
}
bool next_permu(int a[], int n) {
    register int i, j, t;
    for (i = n - 2; i >= 0 && a[i] > a[i + 1]; i --);
    if (i < 0) return false;
    for (j = n - 1; a[i] > a[j]; j --);
    t = a[i], a[i] = a[j], a[j] = t;
    for (i ++, j = n - 1; i < j; i ++, j --) t = a[i], a[i] = a[j], a[j] = t;
    return true;
}
void init_permu(int l) {
    static int p[MAX_L];
    for (int i = 0; i < l; i ++) {
        p[i] = i;
    }
    do {
        int good_p = 1;
        for (int i = 0; i < l; i ++) {
            good_p &= p[i] != i;
        }
        if (good_p) {
            int *q = new int[l];
            for (int i = 0; i < l; i ++) {
                q[i] = p[i];
            }
            permu[l].push_back(q);
        }
    } while (next_permu(p, l));
}
struct Answer {
    int len, pos, val[MAX_L];
    void calcul() {
        if (len) return;
        static int p[MAX_L], vis[MAX_L];
        for (int l = 2; ; l ++) {
            if (permu[l].empty()) {
                init_permu(l);
            }
            for (const int* p: permu[l]) {
                for (int c = 2; c < 1 << l; c += 2) {
                    int good_p_c = 1;
                    for (int i = 0; i < l; i ++) {
                        vis[i] = 0;
                    }
                    for (int i = 0; i < l && good_p_c; i ++) {
                        if (vis[i]) continue;
                        int j = i, u = 1, v = 0, w;
                        do {
                            u <<= 1;
                            u -= u >= B ? B : 0;
                            v = v << 1 | (c >> j & 1);
                            v -= v >= B ? B : 0;
                            vis[j] = 1;
                            j = p[j];
                        } while (j != i);
                        u = 1 - u;
                        u += u < 0 ? B : 0;
                        w = gcd(u, B);
                        if (v % w) {
                            good_p_c = 0;
                            break;
                        }
                        int uu = u / w, vv = v / w, bb = B / w;
                        int t_ = 1ll * vv * inv(uu, bb) % bb, t, good_t = 0;
                        for (; t_ < B; t_ += bb) {
                            j = i, t = t_, good_t = 1;
                            do {
                                val[j] = t;
                                t = t << 1 | (c >> j & 1);
                                good_t &= (t >= B) == (c >> j + 1 & 1);
                                t -= t >= B ? B : 0;
                                j = p[j];
                            } while (j != i && good_t);
                            if (good_t) break;
                        }
                        good_p_c &= good_t;
                    }
                    if (good_p_c) {
                        len = l;
                        for (pos = 0; ~c >> pos & 1; pos ++);
                        return;
                    }
                }
            }
        }
    }
    void write() {
        if (N < len) {
            write_int(-1), write_char('\n');
        } else {
            for (int i = len - 1; i >= pos; i --) {
                write_int(val[i]), write_char(' ');
            }
            for (int i = 0; i < N - len; i ++) {
                write_int(B - 1), write_char(' ');
            }
            for (int i = pos - 1; i >= 0; i --) {
                write_int(val[i]), write_char(i ? ' ' : '\n');
            }
        }
    }
} ans[MAX_B];

int main() {
    for (T = read_int(); T --; ) {        
        N = read_int(), B = read_int();
        ans[B].calcul();
        ans[B].write();
    }
    write_flush();
    return 0;
}