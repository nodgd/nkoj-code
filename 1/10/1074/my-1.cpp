#include <cstdio>

using namespace std;

const int MAX_N = 10 + 5;

int n;
int edge[MAX_N];
int used_flag;
int ans_mat[MAX_N];
int ans_cnt;

void dfs(int i) {
    if (i > n) {
        ans_cnt ++;
        for (int j = 1; j <= n; j ++) {
            printf("%d ", ans_mat[j]);
        }
        printf("\n");
        return;
    }
    for (int j = 1; j <= n; j ++) {
        if ((~used_flag >> j & 1) && (edge[i] >> j & 1)) {
            used_flag ^= 1 << j;
            ans_mat[i] = j;
            dfs(i + 1);
            used_flag ^= 1 << j;
        }
    }
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            int t;
            scanf("%d", &t);
            edge[i] |= t << j;
        }
    }
    used_flag = 0;
    ans_cnt = 0;
    dfs(1);
    printf("%d\n", ans_cnt);
    return 0;
}