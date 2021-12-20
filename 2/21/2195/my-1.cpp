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
const int MAX_M = 300000 + 5;

int N, M;
int elast[MAX_N];
struct Edge { 
    int y, z, next;
} e[MAX_M];
i64 dis[MAX_N];
priority_queue<pair<i64,int>> pq;

int main() {
    N = read_int() + 1, M = read_int();
    for (int i = 1, x; i <= M; i ++) {
        x = read_int(), e[i].y = read_int(), e[i].z = read_int();
        if (e[i].y == 1) e[i].y = N;
        e[i].next = elast[x], elast[x] = i;
    }
    for (int i = 2; i <= N; i ++) dis[i] = 1e18;
    pq.push(make_pair(-dis[1], 1));
    while (!pq.empty()) {
        pair<i64,int> t = pq.top();
        pq.pop();
        int x = t.second;
        if (dis[x] != -t.first) continue;
        if (x == N) break;
        for (int j = elast[x]; j; j = e[j].next) {
            int y = e[j].y;
            if (dis[y] > dis[x] + e[j].z) {
                dis[y] = dis[x] + e[j].z;
                pq.push(make_pair(-dis[y], y));
            }
        }
    }
    printf("%lld\n", dis[N] == 1e18 ? -1 : dis[N]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}