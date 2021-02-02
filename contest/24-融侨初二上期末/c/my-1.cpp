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
const int MAX_M = 300000 + 5;

int N, M;
int elast[MAX_N], st[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_M];
int vis[MAX_N], vis_;

bool check(int D) {
    queue<int> q;
    vis_ ++;
    for (int i = 1; i <= N; i ++) {
        if (st[i]) {
            q.push(i);
            vis[i] = vis_;
        }
    }
    int n = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        n ++;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].z <= D && vis[v] != vis_) {
                vis[v] = vis_;
                q.push(v);
            }
        }
    }
    return n == N;
}

int main() {
    N = read_int();
    M = read_int();
    int l = 0, r = 0;
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
        e[i].next = elast[x];
        elast[x] = i;
        r = r < e[i].z ? e[i].z : r;
    }
    for (int i = 1; i <= N; i ++) {
        st[i] = read_int();
    }
    if (!check(r)) {
        printf("-1\n");
        return 0;
    }
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}