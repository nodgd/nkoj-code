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

int N, Q, P;
struct p32 {
    int s, i;
} a[MAX_N];
bool operator < (const p32 &a, const p32 &b) {
    return a.s < b.s || a.s == b.s && a.i < b.i;
}

inline void update_ans(int ans[], int s, int l, int r) {
    int t = abs(s - P);
    if (l > r) {
        swap(l, r);
    }
    if (ans[0] > t || ans[0] == t && (ans[2] > l || ans[2] == l && ans[3] > r)) {
        ans[0] = t, ans[1] = s, ans[2] = l, ans[3] = r;
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].s = a[i - 1].s + read_int();
        a[i].i = i;
    }
    sort(a, a + N + 1);
    while (Q --) {
        P = read_int();
        int ans[4] = {INT_MAX, 0, 0, 0};
        for (int i = 0, j = 0; i <= N; i ++) {
            for (; j < N && a[j].s < a[i].s + P; j ++);
            if (j <= N) update_ans(ans, a[j].s - a[i].s, a[i].i, a[j].i);
            if (i < j - 1) update_ans(ans, a[j - 1].s - a[i].s, a[i].i, a[j - 1].i);
        }
        printf("%d %d %d\n", ans[1], ans[2] + 1, ans[3]);
    }
    return 0;
}