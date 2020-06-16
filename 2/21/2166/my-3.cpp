#include <bits/stdc++.h>

using namespace std;

int N, a[25][25];
int best[25];   //第i个人的效益最高的工作，效益为best[i]
int sum_best[25];   //第i~N个人，都取收益最高的工作
int ans = -999999999;
bool done[25];

//当前给第i个人找工作，前i-1个人效益总和为sum
void dfs(int i, int sum) {
    if (i > N) {    //所有人都找到了工作
        ans = max(ans, sum);
        return;
    }
    if (sum + sum_best[i] <= ans) { //用理想情况剪枝
        return;
    }
    for (int j = 1; j <= N; j ++) { //枚举第i个人进行第j份工作
        if (done[j] == false) { //如果工作j还没人做
            done[j] = true;
            dfs(i + 1, sum + a[i][j]);
            done[j] = false;
        }
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
            best[i] = max(best[i], a[i][j]);
        }
    }
    for (int i = N; i >= 1; i --) {
        sum_best[i] = sum_best[i + 1] + best[i];
    }
    dfs(1, 0);
    printf("%d\n", ans);
    return 0;
}