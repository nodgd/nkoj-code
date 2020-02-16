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

const int MAX_N = 30000 + 5;
const int MAX_M = 100000 + 5;

int N, M;
pair<int, int> e[MAX_M];
int s[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].first = read_int();
        e[i].second = read_int();
    }
    sort(e + 1, e + 1 + M);
    s[1] = 1;
    for (int i = 2; i <= N; i ++) {
        s[i] = i;
        for (int j = i - 1; j >= 1; j --) {
            if (*lower_bound(e + 1, e + 1 + M, make_pair(s[j], s[j + 1])) != make_pair(s[j], s[j + 1])) {
                break;
            }
            swap(s[j], s[j + 1]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", s[i], i < N ? ' ' : '\n');
    }
    return 0;
}