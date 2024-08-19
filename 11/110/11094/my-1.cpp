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

const int MAX_Q = 100000 + 5;
const int MAX_N = 10000000 + 5;

int Q, N, qn[MAX_Q];
vector<int> prime;
struct Item {
    char isp, cnt, psk, mxk;
} num[MAX_N];
int ans[MAX_N];

int main() {
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        N = max(N, qn[i] = read_int());
    }
    for (int i = 2; i <= N; i ++) {
        num[i].isp = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (num[i].isp) {
            prime.push_back(i);
            num[i].cnt = 1;
            num[i].psk = 1;
            num[i].mxk = 1;
        }
        for (int p: prime) {
            int k = i * p;
            if (k > N) break;
            num[k].isp = 0;
            num[k].cnt = num[i].cnt + 1;
            if (i % p) {
                num[k].psk = 1;
                num[k].mxk = num[i].mxk;
            } else {
                num[k].psk = num[i].psk + 1;
                num[k].mxk = max(num[i].mxk, num[k].psk);
                break;
            }
        }
    }
    for (int i = 2; i <= N; i ++) {
        ans[i] = ans[i - 1] + ((~num[i].cnt & 1) && num[i].cnt >= num[i].mxk * 2);
    }
    for (int i = 1; i <= Q; i ++) {
        write_int(ans[qn[i]]), write_char('\n');
    }
    write_flush();
    return 0;
}