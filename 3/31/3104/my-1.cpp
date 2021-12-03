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

const int MAX_N = 200000 + 5;
const int P = 10007;

int N;
vector<int> e[MAX_N];
int a[MAX_N], ans1, ans2;

int main() {
    N = read_int();
    for (int i = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        e[x].push_back(y), e[y].push_back(x);
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        int t = 0, s = 0;
        for (int j: e[i]) {
            ans1 = max(ans1, t * a[j]);
            ans2 = (ans2 + s * a[j]) % P;
            t = max(t, a[j]);
            s += a[j], s -= s >= P ? P : 0;
        }
    }
    ans2 = ans2 * 2 % P;
    printf("%lld %lld\n", ans1, ans2);
    return 0;
}