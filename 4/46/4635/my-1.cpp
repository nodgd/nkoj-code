#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int T, F, N, sg[MAX_N], vis[MAX_N];

int main() {
    scanf("%d%d", &T, &F);
    for (int x = F; x <= 100000; x ++) {
        for (int i = 2; i * i <= x; i ++) {
            int y = x / i, b = x % y, a = i - b;
            vis[(a & 1 ? sg[y] : 0) ^ (b & 1 ? sg[y + 1] : 0)] = x;
        }
        for (int y = 1; y * y <= x; y ++) {
            int b = x % y, a = x / y - b;
            if (a + b <= 1) continue;
            vis[(a & 1 ? sg[y] : 0) ^ (b & 1 ? sg[y + 1] : 0)] = x;
            a -= y + 1, b += y;
            if (a < 0 || b < 0 || a + b <= 1) continue;
            vis[(a & 1 ? sg[y] : 0) ^ (b & 1 ? sg[y + 1] : 0)] = x;
        }
        for (int &i = sg[x] = 0; vis[i] == x; i ++);
    }
    for (int i = 1; i <= T; i ++) {
        scanf("%d", &N);
        int res = 0, x;
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &x);
            res ^= sg[x];
        }
        printf("%d%c", res > 0, i < T ? ' ' : '\n');
    }
    return 0;
}