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

const int MAX_N = 50000 + 5;
const int INF32 = 1e9;

int N;
int x[MAX_N], y[MAX_N], z[MAX_N];
int dis[MAX_N], vis[MAX_N];
long long ans;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        x[i] = read_int();
        y[i] = read_int();
        z[i] = read_int();
        dis[i] = INF32;
    }
    dis[1] = 0;
    for (int i = 1; i <= N; i ++) {
        int k = -1, t = INF32;
        for (int j = 1; j <= N; j ++) {
            if (!vis[j] && t > dis[j]) {
                k = j, t = dis[j];
            }
        }
        ans += dis[k];
        dis[k] = 0;
        vis[k] = 1;
        for (int j = 1; j <= N; j ++) {
            int d = abs(x[k] - x[j]) + abs(y[k] - y[j]) + abs(z[k] - z[j]);
            if (dis[j] > d) {
                dis[j] = d;
            }
        }
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}