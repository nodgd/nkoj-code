#include <bits/stdc++.h>

using namespace std;

int N, x[20], y[20], ans = 0;
bool vis[20];

//计算从牛i到牛j的方向，返回0(无方向，走不过去),1,2,3,4
int get_direction(int i, int j) {
    if (x[i] == x[j]) {
        return y[i] < y[j] ? 1 : 2;
    } else if (y[i] == y[j]) {
        return x[i] < x[j] ? 3 : 4;
    } else {
        return 0;
    }
}

//现在位于第i头牛的位置，已经走过k头牛
//上一步方向为dir（上1 下2 左3 右4）
void dfs(int i, int k, int dir) {
    if (k == N + 1) {       //已经走了N+1头牛
        ans += (i == N + 1);  //如果最后一头牛是第N+1头牛(原点)，答案+1
        return;
    }
    vis[i] = true;  //把第i头牛标记为已经去过
    for (int j = 1; j <= N + 1; j ++) {
        if (!vis[j]) {
            int d = get_direction(i, j);
            if (d && d != dir) {
                dfs(j, k + 1, d);
            }
        }
    }
    vis[i] = false;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &x[i], &y[i]);
    }
    //第0头牛就是原点，已经走过0头，上一步没有方向
    dfs(0, 0, 0); 
    printf("%d\n", ans);
    return 0;
}