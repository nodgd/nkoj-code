#include <bits/stdc++.h>

using namespace std;

int V, G;
int need[30];
int a[20][30];  //每个饲料提供的营养
int used[20];   //搜索时，第i个饲料是否正在使用

int ans_n = 999;//当前最优解，用了多少种饲料
int ans[20];    //当前最优解，是否用了第i个饲料


bool check() {  //判断当前方案行不行
    for (int j = 1; j <= V; j ++) { //判断第j种营养
        int sum = 0;
        for (int k = 1; k <= G; k ++) {
            if (used[k]) {
                sum += a[k][j];
            }
        }
        if (sum < need[j]) {//当前选择的方案第j种营养不够
            return false;
        }
    }
    return true;
}

//当前正在考虑第i种饲料，已经选了cnt种饲料
void dfs(int i, int cnt) {
    if (i > G) {    //饲料都讨论完了
        if (ans_n > cnt && check()) {    //更新答案和答案的方案
            ans_n = cnt;
            for (int k = 1; k <= G; k ++) {
                ans[k] = used[k];
            }
        }
        return;
    }
    //先考虑，使用第i种饲料
    used[i] = true;
    dfs(i + 1, cnt + 1);
    used[i] = false;
    //不适用第i种饲料
    dfs(i + 1, cnt);
}

int main() {
    scanf("%d", &V);
    for (int i = 1; i <= V; i ++) {
        scanf("%d", &need[i]);
    }
    scanf("%d", &G);
    for (int i = 1; i <= G; i ++) {
        for (int j = 1; j <= V; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    dfs(1, 0);
    printf("%d\n", ans_n);
    for (int i = 1; i <= G; i ++) {
        if (ans[i]) {
            printf("%d ", i);
        }
    }
    printf("\n");
    return 0;
}