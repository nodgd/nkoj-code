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

int T, N, M, K;
int c[MAX_N];
struct Edge {
    int x, y, c;
} e[MAX_M];
vector<int> edge[MAX_N];
int ind[MAX_N], q[MAX_N], qh, qt;

void solve() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int();
        e[i].y = read_int();
        e[i].c = read_int();
    }
    K = 0;
    for (int i = 1; i <= N; i ++) {
        c[i] = read_int();
        K += 2 - c[i];
        ind[i] = 0;
        edge[i].clear();
    }
    for (int i = 1; i <= M; i ++) {
        int x = e[i].x, y = e[i].y;
        if (c[x] == c[y] && c[x] != e[i].c) {
            printf("NO\n");
            return;
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x = e[i].x, y = e[i].y;
        if (c[x] == c[y]) continue;
        if (c[x] != e[i].c) swap(x, y);
        ind[y] ++;
        edge[x].push_back(y);
    }
    qh = qt = 0;
    for (int i = 1; i <= N; i ++) {
        if (!ind[i]) {
            q[qt ++] = i;
        }
    }
    while (qh != qt) {
        int u = q[qh ++];
        for (int v: edge[u]) {
            if (!-- ind[v]) {
                q[qt ++] = v;
            }
        }
    }
    if (qh != N) {
        printf("NO\n");
        return;
    }
    printf("YES\n");
    printf("%d\n", K);
    for (int i = 0; i < N; i ++) {
        int x = q[i];
        printf("%d 1\n", x);
        if (c[x] == 0) {
            printf("%d 0\n", x);
        }
    }
}

int main() {
    for (T = read_int(); T --; ) {
        solve();
    }
    return 0;
}