#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 255;

int N, ans_cnt;
char a[MAX_N][MAX_N];
vector<int> ans, now;

void gauss_dfs(int i, int cnt) {
    if (i == 0) {
        if (ans_cnt > cnt) {
            ans_cnt = cnt;
            ans = now;
        }
        return;
    }
    if (cnt >= ans_cnt) {
        return;
    }
    if (a[i][N + 1] == 0) {
        gauss_dfs(i - 1, cnt);
    }
    if (a[i][N + 1] == a[i][i]) {
        for (int k = i - 1; k >= 1; k --) {
            a[k][N + 1] ^= a[k][i];
        }
        now.push_back(i);
        gauss_dfs(i - 1, cnt + 1);
        now.pop_back();
        for (int k = i - 1; k >= 1; k --) {
            a[k][N + 1] ^= a[k][i];
        }
    }
}
void gauss() {
    for (int i = 1, k; i <= N; i ++) {
        for (k = i; k <= N && !a[k][i]; k ++);
        if (k > N) {
            continue;
        }
        if (k != i) {
            for (int j = N + 1; j >= i; j --) {
                swap(a[k][j], a[i][j]);
            }
        }
        for (k = i + 1; k <= N; k ++) {
            if (a[k][i]) {
                for (int j = N + 1; j >= i; j --) {
                    a[k][j] ^= a[i][j];
                }
            }
        }
    }
    ans_cnt = 1e9;
    gauss_dfs(N, 0);
}
int main() {
    scanf("%d", &N);
    for (int i = 1, k; i <= N; i ++) {
        for (int k; scanf("%d", &k) && k != -1; a[k][N + 1 - i] = 1);
        a[i][N + 1] = 1;
    }
    gauss();
    if (ans_cnt <= N) {
        for (int i = 0, n = ans.size(); i < n; i ++) {
            printf("%d%c", N + 1 - ans[i], i + 1 < n ? ' ' : '\n');
        }
    } else {
        printf("No solution\n");
    }
    return 0;
}