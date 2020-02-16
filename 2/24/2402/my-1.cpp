#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 16 | 5;
const int INF32 = 999999999;

int read_4x4() {
    int x = 0;
    for (int i = 0; i < 16; i ++) {
        char ch = getchar();
        while (ch < '0') {
            ch = getchar();
        }
        x = x << 1 | ch & 1;
    }
    return x;
}

int bfs(int st, int en) {
    static int dis[MAX_N];
    if (st == en) {
        return 0;
    }
    int N = 1 << 16;
    for (int i = 0; i < N; i ++) {
        dis[i] = INF32;
    }
    dis[st] = 0;
    queue<int> q;
    q.push(st);
    while (q.size()) {
        int x = q.front();
        q.pop();
        for (int i = 0; i < 4; i ++) {
            for (int j = 0; j < 4; j ++) {
                int k1 = i << 2 | j;
                int k2 = i + 1 << 2 | j;
                int k3 = i << 2 | j + 1;
                if (i < 3 && (x >> k1 & 1) != (x >> k2 & 1)) {
                    int y = x ^ 1 << k1 ^ 1 << k2;
                    if (dis[y] > dis[x] + 1) {
                        dis[y] = dis[x] + 1;
                        if (y == en) {
                            return dis[y];
                        }
                        q.push(y);
                    }
                }
                if (j < 3 && (x >> k1 & 1) != (x >> k3 & 1)) {
                    int y = x ^ 1 << k1 ^ 1 << k3;
                    if (dis[y] > dis[x] + 1) {
                        dis[y] = dis[x] + 1;
                        if (y == en) {
                            return dis[y];
                        }
                        q.push(y);
                    }
                }
            }
        }
    }
    return -1;
}

int main() {
    int st = read_4x4();
    int en = read_4x4();
    int ans = bfs(st, en);
    printf("%d\n", ans);
    return 0;
}