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

const int MAX_N = 300000 +5;
const int MAX_E = 1000000 +5;

int N, M, K;
int E, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_E];
int dis[MAX_N], fro[MAX_N], ans[MAX_N], sp[MAX_N];
priority_queue<pair<int, int>> pq;

int main(){
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        E ++, e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E;
        E ++, e[E].y = x, e[E].z = z, e[E].next = elast[y], elast[y] = E;
    }
    for (int i = 1; i <= N; i ++) {
        dis[i] = ans[i] = 1e9;
    }
    for (int i = 1; i <= K; i ++) {
        int x = sp[i] = read_int();
        dis[x] = 0, fro[x] = x;
        pq.push(make_pair(0, x));
    }
    while (pq.size()) {
        pair<int,int> t = pq.top();
        pq.pop();
        int x = t.second;
        if (t.first != -dis[x]) continue;
        for (int j = elast[x]; j; j = e[j].next) {
            int y = e[j].y;
            if (dis[y] > dis[x] + e[j].z){
                dis[y] = dis[x] + e[j].z;
                fro[y] = fro[x];
                pq.push(make_pair(-dis[y], y));
            }
        }
    }
    for (int i = 1; i <= E; i += 2) {
        int x = e[i + 1].y, y = e[i].y, z = e[i].z;
        if (fro[x] != fro[y]) {
            int d = dis[x] + dis[y] + z;
            ans[fro[x]] = min(ans[fro[x]], d);
            ans[fro[y]] = min(ans[fro[y]], d);
        }
    }
    for (int i = 1; i <= K; i ++) {
        int d = ans[sp[i]] < 1e9 ? ans[sp[i]] : -1;
        printf("%d%c", d, i < K ? ' ' : '\n');
    }
    return 0;
}