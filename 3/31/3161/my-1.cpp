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

const int MAX_N = 1000 + 5;
const int MAX_M = 500000 + 5;

int N, M, A;
int a[MAX_N];
multiset<int> s;

int main() {
    N = read_int();
    M = N * (N - 1) >> 1;
    for (int i = 1; i <= M; i ++) {
        int d = read_int();
        s.insert(d);
    }
    int A = *-- s.end();
    for (int i = 1; i < N; i += 2) {
        a[i] = *-- s.end();
        a[i + 1] = A - a[i];
        s.erase(s.lower_bound(a[i] - a[i + 1]));
        for (int j = 1; j < i; j ++) {
            s.erase(s.lower_bound(abs(a[i] - a[j])));
            s.erase(s.lower_bound(abs(a[i + 1] - a[j])));
        }
    }
    if (s.size()) {
        a[N] = *-- s.end();
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", a[i]);
    }
    return 0;
}