#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N, ans;
char e[MAX_N][MAX_N];
int lin0[MAX_N], lin[MAX_N], vis[MAX_N], vis_;

int hungary(int u) {
    for (int v = 1; v <= N; v ++) {
        if (!e[u][v] && vis[v] != vis_) {
            vis[v] = vis_;
            if (!lin[v] || hungary(lin[v])) {
                lin[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    scanf("%d", &N);
    while (true) {
        int x, y;
        scanf("%d%d", &x, &y);
        if (!x && !y) {
            break;
        }
        e[y][x] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    if (ans < N) {
        printf("none\n");
        return 0;
    }
    for (int j = 1; j <= N; j ++) {
        lin0[j] = lin[j];
    }
    int ans_cnt = 0;
    for (int j = 1; j <= N; j ++) {
        e[lin0[j]][j] = 1;
        ans = 0;
        for (int i = 1; i <= N; i ++) {
            lin[i] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            vis_ ++;
            ans += hungary(i);
        }
        if (ans < N) {
            printf("%d %d\n", j, lin0[j]);
            ans_cnt ++;
        }
        e[lin0[j]][j] = 0;
    }
    if (!ans_cnt) {
        printf("none\n");
    }
    return 0;
}