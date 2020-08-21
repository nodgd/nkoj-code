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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 100 + 5;
const int MAX_LEN = 10000 + 5;
const int MAX_M = 1000000 + 5;

int N, M;
char a[MAX_N][MAX_LEN];
int b[MAX_N];
bool is_ans[MAX_M];

bool is_prime(int x) {
    if (x < 2 || x > 2 && ~x & 1) {
        return false;
    }
    for (int i = 3; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}
int str_mod(char* s, int p) {
    int res = 0, flag = 1;
    if (*s == '-') {
        flag = -1;
        s ++;
    }
    for (; *s >= '0'; s ++) {
        res = (res * 10ll + (*s - '0')) % p;
    }
    res = (p + flag * res) % p;
    return res;
}
int check(int x, int p) {
    int y = 0;
    for (int i = N; i >= 0; i --) {
        y = (1ll * y * x + b[i]) % p;
    }
    return y;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 0; i <= N; i ++) {
        read_string(a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        is_ans[i] = true;
    }
    for (int k = 1, p = 10007; k <= 4; p += 2) {
        if (is_prime(p)) {
            k ++;
            for (int i = 0; i <= N; i ++) {
                b[i] = str_mod(a[i], p);
            }
            for (int i = 1; i <= p; i ++) {
                if (check(i, p)) {
                    for (int j = i; j <= M; j += p) {
                        is_ans[j] = false;
                    }
                }
            }
        }
    }
    int cnt = 0;
    for (int i = 1; i <= M; i ++) {
        cnt += is_ans[i];
    }
    printf("%d\n", cnt);
    for (int i = 1; i <= M; i ++) {
        if (is_ans[i]) {
            printf("%d\n", i);
        }
    }
    return 0;
}