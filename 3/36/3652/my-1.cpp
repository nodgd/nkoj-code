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
const int MAX_L = 31 + 5;

int N;
int a[MAX_N], ar[MAX_N]; 
int A, av[MAX_N], ac[MAX_N], al[MAX_N];
int bv[MAX_L], bt[MAX_L];

void push(int v, int t) {
    for (int i = 30; i >= 0; i --) {
        if (v >> i & 1) {
            if (!bv[i]) {
                bv[i] = v, bt[i] = t;
                break;
            } else {
                if (bt[i] < t) swap(bv[i], v), swap(bt[i], t);
                v ^= bv[i];
            }
        }
    }
}
int query(int t) {
    int v = 0;
    for (int i = 30; i >= 0; i --) {
        if (bt[i] >= t) v = max(v, v ^ bv[i]);
    }
    return v;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ar[i] = N;
        av[i] = abs(a[i]);
    }
    sort(av + 1, av + 1 + N);
    A = unique(av + 1, av + 1 + N) - av - 1;
    for (int i = 1; i <= N; i ++) {
        int j = lower_bound(av + 1, av + 1 + A, abs(a[i])) - av;
        if (a[i] > 0 && ++ ac[j] == 1) al[j] = i;
        else if (a[i] < 0 && -- ac[j] == 0) ar[al[j]] = i - 1; 
        else a[i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        if (a[i] > 0) push(a[i], ar[i]);
        write_int(query(i)), write_char('\n');
    }
    write_flush();
    return 0;
}