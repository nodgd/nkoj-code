#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int T, N, K;
int a[MAX_N], c[MAX_N];
int ans, ansx, ansy;

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &K);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
            c[a[i]] ++;
        }
        ans = 1e9;
        for (int x = 1, y = 1, t = -N; x <= N; x ++) {
            for (; y <= N && t < K; y ++) {
                t += c[y] * 2;
            }
            if (t >= K && ans > y - x) {
                ans = y - x;
                ansx = x;
                ansy = y - 1;
            }
        }
        printf("%d %d\n", ansx, ansy);
        for (int i = 1; i <= N; i ++) {
            c[i] = 0;
        }
    }
    return 0;
}