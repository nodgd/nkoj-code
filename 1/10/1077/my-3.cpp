#include <bits/stdc++.h>

using namespace std;

int N, ans = 0;
int a[20];

bool p[20];      //每列是否被占
bool q[30];      //每条/的对角线是否被占
bool r[30];      //每条\对角线是否被占

void dfs(int x) {
    if (x > N) {
        if (++ ans <= 3) {
            for (int i = 1; i <= N; i ++) {
                printf("%d ", a[i]);
            }
            printf("\n");
        }
        return;
    }
    for (int y = 1; y <= N; y ++) {
        if (!p[y] && !q[x + y] && !r[x - y + N]) {
            p[y] = q[x + y] = r[x - y + N] = true; //标记为已占用
            a[x] = y;
            dfs(x + 1);
            p[y] = q[x + y] = r[x - y + N] = false; //取消标记
        }
    }
}

int main() {
    scanf("%d", &N);
    dfs(1);
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}