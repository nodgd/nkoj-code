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
const int MAX_M = 200000 + 5;

int N, M;
int a[MAX_N], fath[MAX_N];
struct Edge {
    int x, y, a;
} e[MAX_M];
long long ans;

bool cmp_by_a(const Edge &a, const Edge &b) {
    return a.a > b.a;
}
int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        fath[i] = i;
    }
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int(), e[i].y = read_int();
        e[i].a = min(a[e[i].x], a[e[i].y]);
    }
    sort(e + 1, e + 1 + M, cmp_by_a);
    for (int i = 1; i <= M; i ++) {
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            if (a[x] > a[y]) swap(x, y);
            fath[y] = x;
            ans += a[y] - a[x];
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (fath[i] == i) ans += a[i];
    }
    printf("%lld\n", ans);
    return 0;
}