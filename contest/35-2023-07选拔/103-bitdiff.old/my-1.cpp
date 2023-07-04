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

const int MAX_N = 300000 + 5;
const int S = 512, S_ = 9;

int N, M;
char a[MAX_N], b[1 << 21 | 5];
int f[MAX_N];

int main() {    
    N = read_int(), M = read_int();
    read_string(a + 1);
    for (int i = 1; i <= N; i ++) {
        a[i] -= '0';
    }
    for (int i = 0; i < 1 << 20; i ++) {
        b[i << 1] = b[i];
        b[i << 1 | 1] = b[i] ^ 1;
    }
    for (int i = 1; i + S - 1 <= N; i ++) {
        for (int j = 0; j < S; j ++) {
            f[i] += a[i + j] ^ b[j];
        }
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 1) {
            int k = read_int();
            if (a[k] == 0) {
                for (int j = 0; j < S && j < k; j ++) {
                    f[k - j] += 1 - b[j] * 2;
                }
            } else {
                for (int j = 0; j < S && j < k; j ++) {
                    f[k - j] += b[j] * 2 - 1;
                }
            }
            a[k] ^= 1;
        } else {
            int l = read_int(), r = read_int();
            int L = read_int(), R = read_int();
            int bl = (L + S - 1) >> S_, br = R >> S_;
            int ans = 0;
            if (bl > br) {
                int k = (L & S - 1) + b[br] * S;
                for (; l <= r; l ++, k ++) {
                    ans += a[l] ^ b[k];
                }
            } else {
                if (L < bl << S_) {
                    int k = (L & S - 1) + b[bl - 1] * S;
                    for (; k & S - 1; l ++, k ++) {
                        ans += a[l] ^ b[k];
                    }
                }
                if (br << S_ <= R) {
                    int k = (R & S - 1) + b[br] * S;
                    for (; ~k & S - 1; r --, k --) {
                        ans += a[r] ^ b[k];
                    }
                }
                for (; l < r; l += S, bl ++) {
                    ans += b[bl] ? S - f[l] : f[l];
                }
            }
            printf("%d\n", ans);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}