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

const int MAX_N = 100000 + 5;
const int MAX_M = 5000 + 5;

int N, M, Q;
i64 a[MAX_N], ss[MAX_M];
vector<int> as[MAX_N];
int sc[MAX_M][MAX_M];

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        int sn = read_int();
        for (int j = 1; j <= sn; j ++) {
            int k = read_int();
            ss[i] += a[k];
            as[k].push_back(i);
        }
    }
    for (int i = 1; i <= N; i ++) {
        sort(as[i].begin(), as[i].end());
        for (int j: as[i]) {
            for (int k: as[i]) {
                sc[j][k] ++;
            }
        }
    }
    for (int i = 1; i <= Q; i ++) {
        char op = read_char();
        while (op != '?' && op != '+') {
            op = read_char();
        }
        if (op == '?') {
            int k = read_int();
            printf("%lld\n", ss[k]);
        } else {
            int k = read_int();
            int x = read_int();
            for (int j = 1; j <= M; j ++) {
                ss[j] += x * sc[k][j];
            }
        }
    }
    return 0;
}