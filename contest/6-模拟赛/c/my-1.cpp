#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;
const int MAX_M = 200000 + 5;

int N, R, a[MAX_N];
int ey[MAX_M], enext[MAX_M], elast[MAX_N];
int fath[MAX_N], depth[MAX_N];
i64 tim[MAX_N], ans[MAX_N], answer;
int n, ver[MAX_N];

void dfs_init(int u, int fa) {
    fath[u] = fa;
    depth[u] = depth[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_init(v, u);
        }
    }
}

int main() {
    scanf("%d%d", &N, &R);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_init(R, 0);
    tim[R] = 1;
    for (int i = 1; i <= N; i ++) {
        // printf("i = %d, tim = ", i);
        // for (int i = 1; i <= N; i ++) {
        //     printf("%lld ", tim[i]);
        // }
        // printf("\n");

        n = 0;
        for (int j = i; j; j = fath[j]) {
            ans[i] = max(ans[i], tim[j] - depth[j]);
            ver[++ n] = j;
        }
        ans[i] += depth[i] + a[i];
        printf("ans[%d] = %lld\n", i, ans[i]);
        tim[R] ++;
        for (int j = n; j >= 2; j --) {
            tim[ver[j]] = max(tim[ver[j]], tim[ver[j - 1]]);
        }
        tim[i] = max(tim[i], ans[i] + 1);
        answer = max(answer, ans[i]);
    }
    printf("%lld\n", answer);

    // for (int i = 1; i <= N; i ++) {
    //     printf("ans[%d] = %lld\n", i, ans[i]);
    // }
    return 0;
}