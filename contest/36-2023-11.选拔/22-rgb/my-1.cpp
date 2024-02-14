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
const int MAX_M = 500000 + 5;

int N, M;
int fath[MAX_N], ei[MAX_M];
i64 ans, ans_rgb;
struct Edge {
    int x, y, w, r, g, b;
} e[MAX_M];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

void solve(int r, int g, int b) {
    for (int i = 1; i <= M; i ++) {
        e[i].w = r * e[i].r + g * e[i].g + b * e[i].b;
    }
    sort(ei + 1, ei + 1 + M, [] (int i, int j) {
        return e[i].w < e[j].w;
    });
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    i64 res = 0;
    for (int i = 1, k = 1; i <= M; i ++) {
        auto t = e[ei[i]];
        int x = get_fath(t.x);
        int y = get_fath(t.y);
        if (x != y) {
            res += t.w;
            fath[x] = y;
            if (++ k == N) break;
        }
    }
    if (ans < -res) {
        ans = -res;
        ans_rgb = r * 9 + g * 3 + b;
    }
    
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    res = 0;
    for (int i = M, k = 1; i >= 1; i --) {
        auto t = e[ei[i]];
        int x = get_fath(t.x);
        int y = get_fath(t.y);
        if (x != y) {
            res += t.w;
            fath[x] = y;
            if (++ k == N) break;
        }
    }
    if (ans < res) {
        ans = res;
        ans_rgb = -r * 9 + -g * 3 + -b;
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int(), e[i].y = read_int();
        e[i].r = read_int(), e[i].g = read_int(), e[i].b = read_int();
        ei[i] = i;
    }
    ans = -1e18;
    solve(1, -1, 0);
    solve(1, 0, -1);
    solve(0, 1, -1);
    printf("%lld\n", ans);
    fprintf(stderr, "ans_rgb=%lld\n", ans_rgb);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}