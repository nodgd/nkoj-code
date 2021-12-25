#include <bits/stdc++.h>

using namespace std;

const int INF32 = 200;
int N;
int f[20][20][20][20][2];
bool inq[20][20][20][20][2];
queue<int> q;

void solve() {
    auto state = [] (int x0, int y0, int x1, int y1, int k) -> int {
        return x0 << 16 | y0 << 11 | x1 << 6 | y1 << 1 | k;
    };
    for (int x0 = 0; x0 < N; x0 ++) {
        for (int y0 = 0; y0 < N; y0 ++) {
            for (int x1 = 0; x1 < N; x1 ++) {
                for (int y1 = 0; y1 < N; y1 ++) {
                    auto ff = f[x0][y0][x1][y1];
                    ff[0] = -INF32, ff[1] = INF32;
                    // int dx = abs(x0 - y1), dy = abs(y0 - y1);
                    // if (dx + dy == 0) ff[0] = INF32, ff[1] = 0;
                    // if (dx + dy == 1) ff[0] = INF32;
                    // if (1 <= dx + dy && dx + dy <= 2 && dx * dy == 0) {
                    //     ff[1] = 1;
                    //     q.push(state(x0, y0, x1, y1, 1));
                    //     inq[x0][y0][x1][y1][1] = 1;
                    // }
                }
                auto ff = f[x0][y0][x0][y0];
                ff[0] = 0, ff[1] = INF32;
                q.push(state(x0, y0, x0, y0, 0));
                inq[x0][y0][x0][y0][0] = 1;
                q.push(state(x0, y0, x0, y0, 1));
                inq[x0][y0][x0][y0][1] = 1;
            }
        }
    }
    auto upd0 = [&state] (int x0, int y0, int x1, int y1, int k, int s) -> void {
        if (x0 < 0 || x0 >= N || y0 < 0 || y0 >= N) return;
        if (x0 == x1 && y0 == y1) return;
        if (f[x0][y0][x1][y1][k] >= s) return;
        f[x0][y0][x1][y1][k] = s;
        if (inq[x0][y0][x1][y1][k]) return;
        inq[x0][y0][x1][y1][k] = 1;
        q.push(state(x0, y0, x1, y1, k));
    };
    auto upd1 = [&state] (int x0, int y0, int x1, int y1, int k, int s) -> void {
        if (x1 < 0 || x1 >= N || y1 < 0 || y1 >= N) return;
        if (x0 == x1 && y0 == y1) return;
        if (f[x0][y0][x1][y1][k] <= s) return;
        f[x0][y0][x1][y1][k] = s;
        if (inq[x0][y0][x1][y1][k]) return;
        inq[x0][y0][x1][y1][k] = 1;
        q.push(state(x0, y0, x1, y1, k));
    };
    while (!q.empty()) {
        int s = q.front();
        q.pop();
        int x0, y0, x1, y1, k;
        x0 = s >> 16 & 31, y0 = s >> 11 & 31;
        x1 = s >> 6 & 31, y1 = s >> 1 & 31;
        k = s & 1;
        s = f[x0][y0][x1][y1][k] + 1;
        inq[x0][y0][x1][y1][k] = 1;
        if (k == 1) {
            upd0(x0 - 1, y0, x1, y1, 0, s);
            upd0(x0 + 1, y0, x1, y1, 0, s);
            upd0(x0, y0 - 1, x1, y1, 0, s);
            upd0(x0, y0 + 1, x1, y1, 0, s);
        } else {
            upd1(x0, y0, x1 - 2, y1, 1, s);
            upd1(x0, y0, x1 - 1, y1, 1, s);
            upd1(x0, y0, x1 + 1, y1, 1, s);
            upd1(x0, y0, x1 + 2, y1, 1, s);
            upd1(x0, y0, x1, y1 - 2, 1, s);
            upd1(x0, y0, x1, y1 - 1, 1, s);
            upd1(x0, y0, x1, y1 + 1, 1, s);
            upd1(x0, y0, x1, y1 + 2, 1, s);
        }
    }
    for (int x1 = 0; x1 < N; x1 ++) {
        for (int y1 = 0; y1 < N; y1 ++) {
            printf("x1=%d, y1=%d\n", x1, y1);
            for (int x0 = 0; x0 < N; x0 ++) {
                for (int y0 = 0; y0 < N; y0 ++) {
                    auto ff = f[x0][y0][x1][y1];
                    printf("(%3d,%3d)    ", ff[0], ff[1]);
                }
                printf("\n");
            }
            printf("\n");
        }
    }
}

int main() {
    int x0, y0, x1, y1;
    scanf("%d%d%d%d%d", &N, &x0, &y0, &x1, &y1);
    x0 --, y0 --, x1 --, y1 --;
    if (abs(x0 - x1) + abs(y0 - y1) == 1) {
        printf("WHITE 1\n");
    } else {
        solve();
        printf("BLACK %d\n", f[x0][y0][x1][y1][0]);
    }
    return 0;
}