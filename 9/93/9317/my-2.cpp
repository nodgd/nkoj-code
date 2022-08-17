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
const int INF32 = 1.01e9;

int N, ans;
struct Person {
    int x, y, d;
    inline int get_x(int k) {
        k &= 7;
        if (k == 0) return x;
        if (k == 1) return x + y;
        if (k == 2) return y;
        if (k == 3) return y - x;
        if (k == 4) return -x;
        if (k == 5) return -x - y;
        if (k == 6) return -y;
        if (k == 7) return x - y;
        return 0;
    }
    inline int get_y(int k) {
        k &= 7;
        if (k == 0) return y;
        if (k == 1) return y - x;
        if (k == 2) return -x;
        if (k == 3) return -x - y;
        if (k == 4) return -y;
        if (k == 5) return x - y;
        if (k == 6) return x;
        if (k == 7) return x + y;
        return 0;
    }
} a[MAX_N];
inline int get_dis(int i, int j) {
    return abs(a[i].x - a[j].x) + abs(a[i].y - a[j].y);
}
map<int,vector<int>> b[4][8];
int f[MAX_N];
struct HeapNode {
    int v, i, k;
    HeapNode(int i_, int k_) : i(i_), k(k_ & 7) {
        v = get_v();
    }
    inline int get_v() const {
        // return f[i] - a[i].get_x(k) << (k != a[i].d << 1);
        return a[i].get_x(k);
    }
    inline bool operator < (const HeapNode &t) const {
        return v < t.v;
    }
};
priority_queue<HeapNode> pq;

void solve() {
    // 旋转90度，每个人确定方向
    for (int i = 1, t; i <= N; i ++) {
        t = a[i].y, a[i].y = a[i].x, a[i].x = -t;
    }
    for (int i = N; i >= 1; i --) {
        a[i].x -= a[1].x, a[i].y -= a[1].y;
    }
    for (int i = 1; i <= N; i ++) {
        int u = a[i].x + a[i].y, v = a[i].x - a[i].y;
        if (u <= 0 && v <= 0) a[i].d = 0;
        if (u <= 0 && v > 0) a[i].d = 1;
        if (u > 0 && v > 0) a[i].d = 2;
        if (u > 0 && v <= 0) a[i].d = 3;
    }

    // for (int i = 1; i <= N; i ++) {
    //     printf("a[%d]=(%d,%d)%d\n", i, a[i].x, a[i].y, a[i].d);
    // }
    // fflush(stdout);

    // b[行走方向][查询方向] 按需排序
    for (int i = 1; i <= N; i ++) {
        for (int d = a[i].d, k = 2 * d - 1; k <= 2 * d + 1; k ++) {
            b[d][k & 7][a[i].get_y(k)].push_back(i);
        }
    }
    for (int d = 0; d < 4; d ++) {
        for (int k = 2 * d - 1; k <= 2 * d + 1; k ++) {
            for (auto &t: b[d][k & 7]) {
                sort(t.second.begin(), t.second.end(), [&] (int i, int j) {
                    return a[i].get_x(k) > a[j].get_x(k);
                });
            }
        }
    }

    // for (int d = 0; d < 4; d ++) {
    //     for (int k = 0; k < 8; k ++) {
    //         if (b[d][k].empty()) continue;
    //         printf("b[%d][%d]=\n", d, k);
    //         for (const auto &t: b[d][k]) {
    //             printf("       [%d]:", t.first);
    //             for (int i: t.second) {
    //                 printf("%d(%d), ", i, a[i].get_x(k));
    //             }
    //             printf("\n");
    //         }
    //     }
    // }
    // fflush(stdout);


    // 类似Dijkstra
    auto heap_push = [] (int i) {
        for (int d = a[i].d, k = 2 * d - 1; k <= 2 * d + 1; k ++) {
            auto t = HeapNode(i, k);
            printf("        heap_push: (v=%d,i=%d,k=%d)\n", t.v, t.i, t.k);
            pq.push(HeapNode(i, k));
        }
    };
    for (int i = 1; i <= N; i ++) {
        f[i] = INF32;
    }
    f[1] = 0, heap_push(1);
    while (pq.size()) {
        HeapNode u = pq.top();
        pq.pop();
        printf("u=(%d,%d,%d) a[i]=(%d,%d)%d  f=%d\n", u.v, u.i, u.k, a[u.i].x, a[u.i].y, a[u.i].d, f[u.i]);
        if (u.v != u.get_v()) continue;
        int d = u.k - a[u.i].d + 2 & 3, k = u.k ^ 4, j, dis;
        if (!b[d][k].count(a[u.i].get_y(k))) continue;
        auto &bb = b[d][k][a[u.i].get_y(k)];
        printf("    d=%d, k=%d, bb.size=%d\n", d, k, bb.size());
        if (bb.size() <= 10) {
            printf("        bb=");
            for (auto j: bb) printf("%d,", j);
            printf("\n");
        }
        for (; bb.size() && (dis = get_dis(u.i, j = bb.back())) >= f[u.i]; bb.pop_back()) {
            f[j] = min(f[j], dis), heap_push(j);
            printf("    pop a[j=%d]=(%d,%d)%d  f=%d\n", j, a[j].x, a[j].y, a[j].d, f[j]);
        }

        if (1) {
            int xk = a[u.i].get_x(k), yk = a[u.i].get_y(k);
            for (int j = 1; j <= N; j ++) {
                if (a[j].d == d && a[j].get_x(k) <= xk && a[j].get_y(k) == yk) {
                    int dis = get_dis(u.i, j);
                    if (f[u.i] <= dis && f[j] > dis) {
                        printf("{{{ a[%d]=(%d,%d)%d  f=%d  ->  dis=%d  ->  a[%d]=(%d,%d)%d  f=%d }}}\n", u.i, a[u.i].x, a[u.i].y, a[u.i].d, f[u.i], dis, j, a[j].x, a[j].y, a[j].d, f[j]);
                    }
                }
            }
        }

    }

    
    // 统计答案和清空
    int cnt = 0;
    for (int i = 1; i <= N; i ++) {
        cnt += f[i] < INF32;
    }

    // printf("cnt=%d\n", cnt);
    // for (int i = 1; i <= N; i ++) {
    //     printf("f[%d]=%d\n", i, f[i]);
    // }
    // fflush(stdout);

    ans = max(ans, cnt);
    for (int d = 0; d < 4; d ++) {
        for (int k = 0; k < 8; k ++) {
            b[d][k].clear();
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int(), a[i].y = read_int();
    }
    for (int i = 1; i <= 4; i ++) {
        printf("solve\n");
        solve();
        // break;
        printf("\n\n");
    }
    printf("%d\n", ans);
    return 0;
}