#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_K = 500 + 5;

int N, M, K, K1, K2;
int ax[MAX_K], ay[MAX_K], bx[MAX_K], by[MAX_K];
int lin[MAX_K], vis[MAX_K], vis_, ans;
char e[MAX_K][MAX_K];

int hungary(int i) {
    for (int j = 1; j <= K2; j ++) {
        if (e[i][j] && vis[j] != vis_) {
            vis[j] = vis_;
            if (!lin[j] || hungary(lin[j])) {
                lin[j] = i;
                return 1;
            }
        }
    }
    return 0;
}

int main () {
    scanf("%d%d%d\n", &N, &M, &K);
    for (int i = 1; i <= K; i ++) {
        char u, v;
        int x, y;
        scanf("%c%d %c%d\n", &u, &x, &v, &y);
        if (u == 'C') {
            K1 ++;
            ax[K1] = x;
            ay[K1] = y;
        } else {
            K2 ++;
            bx[K2] = x;
            by[K2] = y;
        }
    }
    for (int i = 1; i <= K1; i ++) {
        for (int j = 1; j <= K2; j ++) {
            e[i][j] = ax[i] == by[j] || ay[i] == bx[j];
        }
    }
    for (int i = 1; i <= K1; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", K - ans);
    return 0;
}