// 压一压空间
#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 16;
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

const int MAX_Q = 100000 + 5;
const int MAX_N = 10000000 + 5;

int Q, N;
int qn[MAX_Q], qi[MAX_Q];
struct Item {
    unsigned short c0 : 1;
    unsigned short c1 : 5;
    unsigned short c2 : 5;
    unsigned short c3 : 5;
} a[MAX_N];

int main() {
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        qn[i] = read_int();
        N = max(N, qn[i]);
        qi[i] = i;
    }
    sort(qi + 1, qi + 1 + Q, [] (int i, int j) {
        return qn[i] < qn[j];
    });
    for (int i = 2; i <= N; i ++) {
        a[i].c0 = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (a[i].c0) {
            a[i].c1 = 1;
            a[i].c2 = 1;
            a[i].c3 = 1;
            for (int j = 1; j * i <= N; j ++) {
                a[j * i].c0 = 0;
                a[j * i].c1 = a[j].c1 + 1;
                a[j * i].c2 = 1;
                a[j * i].c3 = a[j].c3;
            }
            if (1ll * i * i > N) continue;
            for (int j = i; j * i <= N; j += i) {
                a[j * i].c2 = a[j].c2 + 1;
                a[j * i].c3 = max(a[j].c3, a[j * i].c2);
            }
        }
    }
    for (int i = 2, j = 1, res = 0; i <= N; i ++) {
        res += (~a[i].c1 & 1) && a[i].c1 >= a[i].c3 * 2;
        for (; j <= Q && qn[qi[j]] == i; j ++) {
            qn[qi[j]] = res;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        write_int(qn[i]), write_char('\n');
    }
    write_flush();
    return 0;
}