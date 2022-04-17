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

typedef long long i64;
const int MAX_K = 100000 + 5;
const int MAX_C = 300 + 5;

int N, K, C;
vector<int> cv[MAX_C];
i64 f[2][MAX_K], s[MAX_K];

int main() {
    N = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        int c = read_int(), v = read_int();
        cv[c].push_back(v);
        C = C < c ? c : C;
    }
    for (int c = 1; c <= C; c ++) {
        int n = cv[c].size();
        sort(cv[c].begin(), cv[c].end(), greater<int>());
        for (int i = 1; i <= n; i ++) {
            s[i] = s[i - 1] + cv[c][i - 1];
        }
        auto f0 = f[~c & 1], f1 = f[c & 1];
        for (int b = 0; b < c; b ++) {
            auto get = [&] (int j, int i) {
                return f0[b + j * c] + s[min(i - j, n)];
            };
            for (int i = 0, j = 0; b + i * c <= K; i ++) {
                for (; j < i && get(j, i) < get(j + 1, i); j ++);
                for (; j > 0 && get(j, i) < get(j - 1, i); j --);
                f1[b + i * c] = get(j, i);
            }
        }
        if (n) {
            printf("c=%d\n", c);
            for (int i = 1; i <= K; i ++) {
                printf("f[%d]=%lld\n", i, f[c & 1][i]);
            }
            printf("\n\n");
        }
    }
    for (int i = 1; i <= K; i ++) {
        printf("%lld%c", f[C & 1][i], i < K ? '\n' : '\n');
    }
    return 0;
}