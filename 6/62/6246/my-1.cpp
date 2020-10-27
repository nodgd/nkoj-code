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
        ans = 0;
        for (int s = 0; s < 1 << N; s ++) {
            int res = 1;
            for (int i = 1; i < X; i ++) {
                for (int j = 1; j < Y; j ++) {
                    int mv = M;
                    for (int k = 0; k < N; k ++) {
                        if (a[k].x1 <= bx[i] && bx[i + 1] <= a[k].x2 &&
                            a[k].y1 <= by[j] && by[j + 1] <= a[k].y2) {
                            mv = min(mv, a[k].v - (s >> k & 1));
                        }
                    }
                    for (int b = (bx[i + 1] - bx[i]) * (by[j + 1] - by[j]); b; b >>= 1) {
                        res = b & 1 ? 1ll * res * mv % P : res;
                        mv = 1ll * mv * mv % P;
                    }
                }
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