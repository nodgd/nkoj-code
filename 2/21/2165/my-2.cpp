#include <bits/stdc++.h>

using namespace std;

int N, nei[25][25];
int color[25], ans = 0;

void dfs(int i) {   //给第i个国家染色
    if (i > N) {
        if (++ ans == 1) {  //第一种方案，字典序最小，输出这个方案
            for (int j = 1; j <= N; j ++) {
                printf("%d", color[j]);
            }
        }
        return;
    }
    for (int c = 1; c <= 4; c ++) { //尝试将第i个国家染成颜色c
        bool ok = true;
        for (int j = 1; j < i; j ++) {  //检查已经染色的国家
            if (nei[i][j] && color[j] == c) {
                ok = false;
                break;
            }
        }
        if (ok) {   //可以染色
            color[i] = c;
            dfs(i + 1);
        }
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &nei[i][j]);
        }
    }
    dfs(1);
    printf("\n%d\n", ans);
    return 0;
}