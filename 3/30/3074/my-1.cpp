#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int INF32 = 1e9;

int N, X, Y;
int a[505][10];
i64 B, bs[52000];
int bt[52000][10][4], bd[52000];
int f_[2][52000], *f0 = f_[0], *f1 = f_[1];
int ans;

// string hex(i64 s) {
//     string t = "";
//     for (int i = 0; i <= Y; i ++) {
//         t += '0' + (s >> i * 4 & 15);
//     }
//     return t;
// }
// string hexi(int i) {
//     // printf("    hexi: i=%d\n", i);
//     string t = to_string(i) + ":";
//     if (i == -1) {
//         for (int j = 0; j <= Y; j ++) t += 'x';
//     } else {
//         i64 s = bs[i];
//         for (int j = 0; j <= Y; j ++) t += '0' + (s >> j * 4 & 15);
//     }
//     return t;
// }

int main() {
    scanf("%d", &N);
    if (N == 1) return printf("0\n"), 0;
    for (int i = 1; i <= N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        assert(1 <= x && x <= 500);
        assert(1 <= y && y <= 8);
        X = max(X, x);
        Y = max(Y, y);
        a[-- x][-- y] = 1;
    }

    //搜出所有可能的插头的最小表示
    function<void(int,int,int,i64)> dfs = [&] (int i, int c, int v, i64 s) {
        if (i > Y) {
            bs[B ++] = s;
        } else {
            dfs(i + 1, c + 1, v | 1 << c + 1, s | (i64)c + 1 << i * 4);
            for (int j = c, u = v; j >= 1; j --) {
                if (u >> j & 1) {
                    dfs(i + 1, c, u, s | (i64)j << i * 4);
                    u ^= 1 << j;
                }
            }
            dfs(i + 1, c, v, s);
        }
    };
    dfs(0, 0, 0, 0);
    sort(bs, bs + B);
    // for (int i = 0; i < B; i ++) {
    //     printf("i=%d, bs=%s\n", i, hex(bs[i]).c_str());
    // }

    //预处理每种插头的每种转移
    auto getid = [] (i64 s) -> int {
        int i = lower_bound(bs, bs + B, s) - bs;
        // printf("    getid: s=%llx, i=%d\n", s, i);
        // fflush(stdout);
        // if (bs[i] != s) fprintf(stderr, "getid error\n");
        return i;
    };
    auto unzip = [] (i64 s, int b[]) -> void {
        for (int i = 0; i <= Y; i ++) {
            b[i] = s >> i * 4 & 15;
        }
    };
    auto zip = [] (const int b[]) -> i64 {
        i64 g[16] = {}, s = 0;
        // printf("    zip\n");
        // fflush(stdout);

        for (int i = 0, k = 0; i <= Y; i ++) {
            if (b[i]) {
                if (!g[b[i]]) g[b[i]] = ++ k;
                s |= (i64)g[b[i]] << i * 4;
            }
        }
        // printf("    zip(");
        // for (int i = 0; i <= Y; i ++) printf("%d", b[i]);
        // printf(")=%lld\n", s);
        // fflush(stdout);

        return s;
    };
    for (int i = 0; i < B; i ++) {
        i64 s = bs[i];
        for (int y1 = 0; y1 < Y; y1 ++) {
            int y2 = y1 + 1, *sy = bt[i][y1], b[16] = {};
            unzip(s, b);
            int u1 = b[y1], u2 = b[y2], c1 = 0, c2 = 0, m = 0;
            for (int j = 0; j <= Y; j ++) {
                c1 += b[j] == u1;
                c2 += b[j] == u2;
                m = max(m, b[j]);
            }
            // printf("()i=%d,y1=%d,y2=%d,s=%llx\n", i, y1, y2, s);
            // fflush(stdout);
            if (u1 && u2 && u1 == u2) {
                sy[0] = sy[1] = sy[2] = sy[3] = -1;
            } else {
                int u = u1 && u2 ? min(u1, u2) : u1 + u2 ? max(u1, u2) : 9;
                if (u1 && u2) {
                    for (int j = 0; j <= Y; j ++) {
                        if (b[j] == u1 || b[j] == u2) b[j] = u;
                    }
                }
                // printf("    u1=%d,u2=%d,u=%d      sy=%p\n", u1, u2, u, sy);
                // fflush(stdout);
                // printf("00\n"), fflush(stdout);
                b[y1] = 0, b[y2] = 0, sy[0] = getid(zip(b));
                // printf("u0\n"), fflush(stdout);
                b[y1] = u, b[y2] = 0, sy[1] = getid(zip(b));
                // printf("0u\n"), fflush(stdout);
                b[y1] = 0, b[y2] = u, sy[2] = getid(zip(b));
                // printf("uu\n"), fflush(stdout);
                b[y1] = u, b[y2] = u, sy[3] = getid(zip(b));
                
                // printf("    u=%d\n", u);
                // fflush(stdout);
                if (u1 && c1 == 1 && !u2 && m > 1) sy[0] = -1;
                if (u2 && c2 == 1 && !u1 && m > 1) sy[0] = -1;
                if (u1 && c1 == 1 && u2 && c2 == 1 && m > 2) sy[0] = -1;
            }
            // printf("i=%d, y1=%d,y2=%d, s=%s:    ", i, y1, y2, hex(s).c_str());
            // printf("sy=%s,  %s,  %s,  %s\n", 
            //     hexi(sy[0]).c_str(), hexi(sy[1]).c_str(), hexi(sy[2]).c_str(), hexi(sy[3]).c_str()
            // );
            // fflush(stdout);
        }
        bd[i] = s >> Y * 4 & 15 ? -1 : getid(s << 4);
    }

    //然后不慌不忙的DP
    for (int i = 0; i < B; i ++) f0[i] = f1[i] = INF32;
    ans = INF32;
    f0[0] = 0;
    for (int x = 0, n = 0; x < X; x ++) {
        for (int y = 0; y < Y; y ++) {
            n += a[x][y] > 0;
            for (int i = 0; i < B; i ++) {
                if (f0[i] >= INF32) continue;
                i64 s = bs[i];
                int b[16] = {};
                unzip(s, b);
                for (int it = 0; it < 4; it ++) {
                    int ii = bt[i][y][it];
                    if (a[x][y] && b[y] + b[y + 1] + it == 0) ii = -1;
                    if (ii != -1) {
                        // if (x == 0 && y == 0 && ii == 0) {
                        //     printf("    axy=%d::i=%d,it=%d  b=%d,%d\n", a[x][y], i, it, b[y], b[y + 1]);
                        // }
                        f1[ii] = min(f1[ii], f0[i] + it - (it >= 2));
                    }
                }
            }
            if (n == N) ans = min(ans, f1[0]);
            else if (n) f1[0] = INF32;

            // printf("x=%d,y=%d,n=%d\n", x, y, n);
            // for (int i = 0; i < B; i ++) {
            //     if (f1[i] < INF32) {
            //         printf("    f[%s]=%d\n", hexi(i).c_str(), f1[i]);
            //     }
            // }
            // printf("\n");
            // fflush(stdout);

            for (int i = 0; i < B; i ++) f0[i] = INF32;
            swap(f0, f1);
        }
        for (int i = 0; i < B; i ++) {
            if (bd[i] != -1) f1[bd[i]] = f0[i];
            f0[i] = INF32;
        }
        swap(f0, f1);
    }
    printf("%d\n", ans);
    return 0;
}