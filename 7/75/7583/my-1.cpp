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

const int MAX_N = 100000 + 5;

int N, a[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) a[i] = read_int();
    sort(a + 1, a + 1 + N, greater<int>());
    int k = 1, r = 0, u = 0;
    for (; a[k + 1] >= k + 1; k ++);
    for (; a[k + r + 1] >= k; r ++);
    u = a[k] - k;
    printf((u | r) & 1 ? "First\n" : "Second\n");
    return 0;
}