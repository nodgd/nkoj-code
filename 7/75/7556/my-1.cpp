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

const int MAX_M = 100000 + 5;
const int MAX_B = 200000 + 5;
const int INF32 = 1e9 + 1e6;

int N, M, B;
struct Window {
    int k, l, r;
    bool operator < (const Window &b) const {
        return k < b.k || k == b.k && r < b.l;
    }
} a[MAX_M], b[MAX_B];
int dis[MAX_B];
priority_queue<pair<int,int>> pq;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        a[i].k = read_int();
        a[i].l = read_int();
        a[i].r = read_int();
    }
    sort(a + 1, a + 1 + M);
    for (int i = 0, j = 1; i <= N + 1; i ++) {
        int t = 0;
        for (; j <= M && a[j].k == i; j ++) {
            if (t < a[j].l) {
                b[++ B] = (Window) {i, t, a[j].l - 1};
            }
            t = a[j].r + 1;
        }
        b[++ B] = (Window) {i, t, INF32};
    }
    for (int i = 1; i <= B; i ++) {
        dis[i] = INF32;
    }
    dis[1] = 0;
    pq.push(make_pair(0, 1));
    while (!pq.empty()) {
        pair<int,int> tmp = pq.top();
        pq.pop();
        int k = tmp.second;
        if (-tmp.first != dis[k]) {
            continue;
        }
        if (b[k].k == N + 1) {
            printf("%d\n", dis[k]);
            break;
        }
        for (int d = -1; d <= 1; d += 2) {
            int j = lower_bound(b + 1, b + 1 + B, (Window) {b[k].k + d, dis[k] + 1, 0}) - b;
            for (; j <= B && b[j].k == b[k].k + d && b[j].l <= b[k].r + 1; j ++) {
                int t = max(b[j].l, dis[k] + 1);
                if (dis[j] > t) {
                    dis[j] = t;
                    pq.push(make_pair(-t, j));
                }
            }
        }
    }
    return 0;
}