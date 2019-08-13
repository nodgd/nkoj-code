#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <ctime>
#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>
#include <stack>
#include <queue>
#include <set>
#include <map>
#include <functional>

using namespace std;

int main() {
    typedef char i8;
    typedef unsigned char u8;
    typedef short i16;
    typedef unsigned short u16;
    typedef int i32;
    typedef unsigned int u32;
    typedef long long i64;
    typedef unsigned long long u64;
    #ifdef __int128_t
        typedef __int128_t i128;
        typedef __uint128_t u128;
    #endif

    static char read_buf[1 << 20];
    char* read_ptr = read_buf;
    char* read_end = read_buf;
    auto read_char = [&] () {
        while (read_ptr == read_end) {
            read_end = read_buf + fread(read_buf, 1, 1 << 20, stdin);
            read_ptr = read_buf;
        }
        return *read_ptr ++;
    };
    auto read_visible_char = [&] () {
        char ch = read_char();
        while (ch <= ' ') {
            ch = read_char();
        }
        return ch;
    };
    auto read_string = [&] (char* s) {
        char ch = read_char();
        while (ch <= ' ') {
            ch = read_char();
        }
        while (ch > ' ') {
            *s++ = ch;
            ch = read_char();
        }
        *s = 0;
    };
    auto read_int = [&] () {
        int x = 0;
        bool flag = false;
        char ch = read_char();
        while (ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };
    auto read_int64 = [&] () {
        i64 x = 0;
        bool flag = false;
        char ch = read_char();
        while (ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };

    const int MAX_N = 100 + 5;
    const int MAX_K = 1000 + 5;
    const int MAX_M = 10000 + 5;
    const int INF32 = 999999999;
    int K, N, M;
    struct Edge {
        int y, z, w, next;
        Edge() : y(0), z(0), w(0), next(0) {
        }
    };
    static Edge e[MAX_M];
    static int elast[MAX_N];
    K = read_int();
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
        e[i].w = read_int();
        e[i].next = elast[x];
        elast[x] = i;
    }
    int ans = [&] (int st, int en) {
        static int dis[MAX_N][MAX_K];
        static bool inq[MAX_N][MAX_K];
        for (int i = 1; i <= N; i ++) {
            for (int k = 0; k <= K; k ++) {
                dis[i][k] = INF32;
            }
        }
        dis[st][0] = 0;
        inq[st][0] = true;
        auto pq_cmp = [&] (const pair<int, int> &a, const pair<int, int> &b) {
            return dis[a.first][a.second] > dis[b.first][b.second];
        };
        priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(pq_cmp)> que(pq_cmp);
        que.push(make_pair(1, 0));
        while (!que.empty()) {
            int u = que.top().first;
            int uk = que.top().second;
            que.pop();
            inq[u][uk] = false;
            // printf("%d %d %d\n", u, uk, dis[u][uk]);
            if (u == en) {
                return dis[u][uk];
            }
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                int vk = uk + e[j].w;
                int vd = dis[u][uk] + e[j].z;
                if (vk <= K && dis[v][vk] > vd) {
                    dis[v][vk] = vd;
                    // printf("->%d %d %d\n", v, vk, dis[v][vk]);
                    if (!inq[v][vk]) {
                        inq[v][vk] = true;
                        que.push(make_pair(v, vk));
                    }
                }
            }
        }
        return -1;
    } (1, N);
    if (ans == -1) {
        printf("NO\n");
    } else {
        printf("%d\n", ans);
    }
    return 0;
}