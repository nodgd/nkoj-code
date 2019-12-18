#include <stdio.h>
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

typedef pair<int, int> Pii;

const int MAX_N = 20000 + 5;

int N;
Pii a[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].first = read_int();
        a[i].second = read_int();
    }
    sort(a + 1, a + 1 + N);
    int ans = 0;
    int x = a[1].first, y = a[1].second;
    for (int i = 2; i <= N; i ++) {
        if (y < a[i].first) {
            ans += y - x;
            x = a[i].first;
            y = a[i].second;
        } else if (y < a[i].second) {
            y = a[i].second;
        }
    }
    ans += y - x;
    printf("%d\n", ans);
    return 0;
}