#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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
inline i64 read_int64() {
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

const int MAX_N = 300000 + 5;

int H, Q, N;
i64 ans_len, ans_pos;
pair<i64, int> ev[MAX_N];

int main() {
    H = read_int();
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int h = read_int();
        i64 l = read_int64();
        i64 r = read_int64();
        int a = read_int();
        l = max(l, 1ll << h - 1);
        r = min(r, (1ll << h) - 1);
        l <<= H - h;
        r = (r + 1 << H - h) - 1;
        if (a) {
            ev[++ N] = make_pair(l, 1);
            ev[++ N] = make_pair(r + 1, -1);
        } else {
            ev[++ N] = make_pair(1ll << H - 1, 1);
            ev[++ N] = make_pair(l, -1);
            ev[++ N] = make_pair(r + 1, 1);
        }
    }
    ev[++ N] = make_pair(1ll << H - 1, 1);
    Q ++;
    sort(ev + 1, ev + 1 + N);
    ev[N + 1].first = 1ll << H;
    for (int i = 1, x = 0; i <= N; i ++) {
        x += ev[i].second;
        i64 len = ev[i + 1].first - ev[i].first;
        if (len > 0 && x == Q) {
            ans_len += len;
            ans_pos = ev[i].first;
        }
    }
    if (ans_len == 0) {
        printf("Game cheated!\n");
    } else if (ans_len > 1) {
        printf("Data not sufficient!\n");
    } else {
        printf("%lld\n", ans_pos);
    }
    return 0;
}