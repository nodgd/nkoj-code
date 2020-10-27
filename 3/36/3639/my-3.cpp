#include <bits/stdc++.h>
#include <bits/extc++.h>

using namespace std;
using namespace __gnu_pbds;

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
typedef __gnu_pbds::priority_queue<pair<i64,int>, greater<pair<i64,int>>, pairing_heap_tag> PairingHeap;

const int MAX_N = 400000 + 5;
const int MAX_E = 2000000 + 5;

int N, M, S, T;
int E, elast[MAX_N], ey[MAX_E], ez[MAX_E], enext[MAX_E];
i64 dis[MAX_N];
PairingHeap pq;
PairingHeap::point_iterator pq_pos[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        ey[i] = read_int();
        ez[i] = read_int();
        enext[i] = elast[x];
        elast[x] = i;
    }
    S = read_int();
    T = read_int();
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e18;
    }
    dis[S] = 0;
    pq_pos[S] = pq.push(make_pair(dis[S], S));
    while (!pq.empty()) {
        auto tmp = pq.top();
        pq.pop();
        int u = tmp.second;
        if (tmp.first != dis[u]) continue;
        if (u == T) break;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (dis[v] > dis[u] + ez[j]) {
                dis[v] = dis[u] + ez[j];
                if (pq_pos[v] != 0) {
                    pq.modify(pq_pos[v], make_pair(dis[v], v));
                } else {
                    // pq_pos[v] = 
                    pq.push(make_pair(dis[v], v));
                }
            }
        }
    }
    printf("%lld\n", dis[T]);
    return 0;
}