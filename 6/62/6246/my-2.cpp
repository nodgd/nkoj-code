#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10 + 5;
const int MAX_B = 22 + 5;
const int P = 1000000007;

int T, H, W, N, M, ans;
int X, bx[MAX_B], Y, by[MAX_B];
struct Rectangle {
    int x1, y1, x2, y2, v;
} a[MAX_N];
int bs[MAX_B][MAX_B], B, bid[1 << 10 | 5];
struct Block {
    int v, s, c, res[2];
} b[MAX_B * MAX_B];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%d%d%d%d", &H, &W, &M, &N);
        bx[1] = 1, bx[X = 2] = H + 1;
        by[1] = 1, by[Y = 2] = W + 1;
        for (int i = 0; i < N; i ++) {
            scanf("%d%d%d%d%d", &a[i].x1, &a[i].y1, &a[i].x2, &a[i].y2, &a[i].v);
            bx[++ X] = a[i].x1, bx[++ X] = ++ a[i].x2;
            by[++ Y] = a[i].y1, by[++ Y] = ++ a[i].y2;
        }
        sort(bx + 1, bx + 1 + X);
        X = unique(bx + 1, bx + 1 + X) - bx - 1;
        sort(by + 1, by + 1 + Y);
        Y = unique(by + 1, by + 1 + Y) - by - 1;
        for (int i = 1; i < X; i ++) {
            for (int j = 1; j < Y; j ++) {
                bs[i][j] = 0;
            }
        }
        for (int k = 0; k < N; k ++) {
            for (int i = 1; i < X && bx[i + 1] <= a[k].x2; i ++) {
                if (a[k].x1 <= bx[i]) {
                    for (int j = 1; j < Y && by[j + 1] <= a[k].y2; j ++) {
                        if (a[k].y1 <= by[j]) {
                            bs[i][j] |= 1 << k;
                        }
                    }
                }
            }
        }
        for (int i = 0; i < 1 << N; i ++) {
            bid[i] = 0;
        }
        B = 0;
        for (int i = 1; i < X; i ++) {
            for (int j = 1; j < Y; j ++) {
                int s = bs[i][j];
                if (!bid[s]) {
                    bid[s] = ++ B;
                    b[B].c = 0;
                    b[B].s = s;
                }
                b[bid[s]].c += (bx[i + 1] - bx[i]) * (by[j + 1] - by[j]);
            }
        }
        for (int i = 1; i <= B; i ++) {
            b[i].v = M;
            for (int k = 0; k < N; k ++) {
                if (b[i].s >> k & 1) {
                    b[i].v = min(b[i].v, a[k].v);
                }
            }
            b[i].res[0] = power_mod(b[i].v, b[i].c);
            b[i].res[1] = power_mod(b[i].v - 1, b[i].c);
        }
        ans = 0;
        for (int s = 0; s < 1 << N; s ++) {
            int res = 1;
            for (int i = 1; i <= B; i ++) {
                int v = M;
                for (int k = 0; k < N; k ++) {
                    if (b[i].s >> k & 1) {
                        v = min(v, a[k].v - (s >> k & 1));
                    }
                }
                res = 1ll * res * b[i].res[v < b[i].v] % P;
            }
            for (int k = 0; k < N; k ++) {
                res = s >> k & 1 ? P - res : res;
            }
            ans += res, ans -= ans >= P ? P : 0;
        }
        printf("%d\n", ans);
    }
    return 0;
}