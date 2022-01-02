#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

const int MAX_N = 500000 + 5;
const i64 INF64 = 1.1e18;

i64 W;
int N;
char s[MAX_N];
int fail[MAX_N];
int M, m[MAX_N];
i64 f[MAX_N];
char vis[MAX_N];

void get_border() {
    for (int i = 2, j = 0; i <= N; i ++) {
        for (; j && s[i] != s[j + 1]; j = fail[j]);
        fail[i] = j += s[i] == s[j + 1];
    }
    M = 0;
    for (int i = fail[N]; i; i = fail[i]) {
        m[++ M] = N - i;
    }
}
void dijkstra() {
    for (int i = 0; i < N; i ++) {
        f[i] = INF64;
        vis[i] = 0;
    }
    f[0] = 0;
    for (int i = 0, k; i < N; i ++) {
        k = -1;
        for (int j = 0; j < N; j ++) {
            if (!vis[j] && (k == -1 || f[k] > f[j])) {
                k = j;
            }
        }
        vis[k] = 1;
        for (int j = 1; j <= M; j ++) {
            int t = k + m[j];
            t -= t >= N ? N : 0;
            if (!vis[t] && f[t] > f[k] + m[j]) {
                f[t] = f[k] + m[j];
            }
        }
    }
}

int main() {
    for (int T = read_int(); T --; ) {
        N = read_int(), W = read_int();
        read_string(s + 1);
        if (W < N) {
            printf("0\n"); 
        } else {
            get_border();
            dijkstra();
            W = W - N;
            i64 ans = 0;
            for (int i = 0; i < N; i ++) {
                if (W >= f[i]) {
                    ans += (W - f[i]) / N + 1;
                }
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}