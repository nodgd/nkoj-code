#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N, a[MAX_N], b[MAX_N], c[MAX_N];
int fb[MAX_N], fc[MAX_N], gc[MAX_N];

void dfs(int i) {
    if (i > N) {
        for (int j = 1; j <= N; j ++) {
            b[fb[j]] = j;
            c[fc[j]] = j;
        }
        for (int j = 1; j <= N; j ++) {
            printf("%d %d\n", b[j], c[j]);
        }
        exit(0);
    }
    for (int j = 1, t, k; j <= N; j ++) {
        t = (b[j] << 1) - a[i];
        if (!fb[j] && 1 <= t && t <= N && gc[t]) {
            for (k = 1; c[k] != t || fc[k]; k ++);
            fb[j] = i;
            fc[k] = i;
            gc[t] --;
            dfs(i + 1);
            fb[j] = 0;
            fc[k] = 0;
            gc[t] ++;
        }
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &b[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &c[i]);
        gc[c[i]] ++;
    }
    dfs(1);
    return 0;
}