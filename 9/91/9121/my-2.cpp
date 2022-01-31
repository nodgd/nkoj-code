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


const int MAX_N = 200000 + 5;

int T, N, K;
int a[MAX_N], c[MAX_N];
int ans, ansx, ansy;

int main() {
    for (T = read_int(); T --; ) {
        N = read_int(), K = read_int();
        for (int i = 1; i <= N; i ++) {
            a[i] = read_int();
            c[a[i]] ++;
        }
        ans = 1e9;
        for (int x = 1, y = 1, t = -N; x <= N; t -= c[x] * 2, x ++) {
            for (; y <= N && t < K; y ++) {
                t += c[y] * 2;
            }
            if (t >= K && ans > y - x) {
                ans = y - x;
                ansx = x;
                ansy = y - 1;
            }
        }
        write_int(ansx), write_char(' ');
        write_int(ansy), write_char('\n');
        vector<int> p;
        p.push_back(0);
        for (int i = 1, t = 0, k = 1; i <= N && k < K; i ++) {
            t += ansx <= a[i] && a[i] <= ansy ? 1 : -1;
            if (t == k) {
                p.push_back(i);
                k ++;
            }
        }
        p.push_back(N);
        for (int i = 0; i + 1 < (int)p.size(); i ++) {
            write_int(p[i] + 1), write_char(' ' );
            write_int(p[i + 1]), write_char('\n');
        }
        for (int i = 1; i <= N; i ++) {
            c[i] = 0;
        }
    }
    write_flush();
    return 0;
}