#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;

int N1, N2, I;
bool e[MAX_N][MAX_N];
int lin[MAX_N], vis[MAX_N];

bool hungary(int u) {
    for (int v = 1; v <= N2; v ++) {
        if (e[u][v] && vis[v] != I) {
            vis[v] = I;
            if (!lin[v] || hungary(lin[v])) {
                lin[v] = u;
                return true;
            }
        }
    }
    return false;
}

int main() {
    scanf("%d%d", &N1, &N2);
    for (int i = 1; i <= N1; i ++) {
        int s, j;
        scanf("%d", &s);
        while (s --) {
            scanf("%d", &j);
            e[i][j] = 1;
        }
    }
    int ans = 0;
    for (I = 1; I <= N1; I ++) {
        ans += hungary(I);
    }
    printf("%d\n", ans);
    return 0;
}