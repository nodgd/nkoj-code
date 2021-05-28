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
const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};

int N, M;
int a[MAX_N][MAX_N];
long long cnt, ans;

struct Node {
    int x, y, a;
    bool operator < (const Node &t) const {
        return a > t.a;
    }
};
priority_queue<Node> pq;

int main() {
    N = read_int(), M = read_int();
    int x0 = read_int(), y0 = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = read_int();
        }
    }
    auto go = [&] (int x, int y) -> void {
        if (x < 1 || x > N || y < 1 || y > M || a[x][y] == -1) return;
        pq.push((Node) {x, y, a[x][y]});
        a[x][y] = -1;
    };
    cnt = 0, ans = a[x0][y0], a[x0][y0] = -1;
    for (int k = 0; k < 4; k ++) {
        go(x0 + dx[k], y0 + dy[k]);
    }
    while (!pq.empty() && pq.top().a < ans) {
        Node t = pq.top();
        pq.pop();
        ans += t.a, cnt ++;
        for (int k = 0; k < 4; k ++) {
            go(t.x + dx[k], t.y + dy[k]);
        }
    }
    printf("%lld %lld\n", cnt, ans);
    return 0;
}