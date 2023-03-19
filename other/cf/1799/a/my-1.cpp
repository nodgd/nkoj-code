#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int T, N, M;
int vis[MAX_N];
int ans[MAX_N];

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            ans[i] = -1;
        }
        int k = N;
        for (int i = 1, x; i <= M; i ++) {
            scanf("%d", &x);
            x -= N;
            if (!vis[x]) {
                vis[x] = 1;
                if (k >= 1) {
                    ans[k] = i;
                }
                k --;
            }
        }
        for (int i = 1; i <= N; i ++) {
            printf("%d%c", ans[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= M; i ++) {
            vis[i] =0 ;
        }
    }
    return 0;
}