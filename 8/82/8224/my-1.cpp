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

const int MAX_N = 800000 + 5;

typedef long long i64;

int N, Q;
int en[MAX_N], ei[MAX_N];
i64 K, qk[MAX_N];
vector<int> e[MAX_N];
vector<int> p;

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        e[i].resize(en[i] = read_int());
        for (int j = 0; j < en[i]; j ++) {
            e[i][j] = read_int();
        }
    }
    if (1) {
        for (int i = 1; i <= Q; i ++) {
            qk[i] = read_int();
            K = max(K, qk[i]);
        }
        for (int i = 0, u = 1; i <= K; i ++) {
            p.push_back(u);
            ++ ei[u] == en[u] ? ei[u] = 0 : 0;
            u = e[u][ei[u]];
        }
        for (int i = 1; i <= Q; i ++) {
            printf("%d\n", p[qk[i]]);
        }
    } else {
        static int vis[MAX_N];
        int cnt = 1, u = 1;
        vis[1] = 1;
        for (; cnt < N; ) {
            do {
                printf("%d ", u);
                ++ ei[u] == en[u] ? ei[u] = 0 : 0;
                u = e[u][ei[u]];
                cnt += !vis[u], vis[u] = 1;
            } while (u != 1);
            printf("1 \n");
        }
    }
    return 0;
}