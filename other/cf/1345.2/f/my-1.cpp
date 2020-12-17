#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 75 + 5;

int T, N, K;
int a[MAX_N], b[MAX_N], c[MAX_N];
int f[MAX_N][MAX_N];
int ans, ans3;
vector<int> ans1, ans2;

void dfs_op(int i, int j) {
    if (i == 0) return;
    int ci = c[i];
    if (i > j && f[i][j] == f[i - 1][j] + b[ci] * (K - 1)) {
        dfs_op(i - 1, j);
        ans2.push_back(ci);
    } else {
        dfs_op(i - 1, j - 1);
        ans1.push_back(ci);
    }
}

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%d%d", &N, &K);
        for (int i = 1; i <= N; i ++) {
            scanf("%d%d", &a[i], &b[i]);
        }
        ans = -1;
        for (int k = 1; k <= N; k ++) {
            for (int i = 1; i <= N; i ++) {
                c[i - (i > k)] = i;
            }
            sort(c + 1, c + N, [&] (int i, int j) {
                return b[i] < b[j];
            });
            for (int i = 1; i < N; i ++) {
                int ci = c[i];
                for (int j = 0; j <= i && j < K; j ++) {
                    f[i][j] = -1e9;
                    if (i > j) {
                        f[i][j] = f[i - 1][j] + b[ci] * (K - 1);
                    }
                    if (j) {
                        f[i][j] = max(f[i][j], f[i - 1][j - 1] + a[ci] + b[ci] * (j - 1));
                    }
                }
            }
            int res = f[N - 1][K - 1];
            res += a[k] + b[k] * (K - 1);
            if (ans < res) {
                ans = res;
                ans1.clear();
                ans2.clear();
                ans3 = k;
                dfs_op(N - 1, K - 1);
            }
        }
        printf("%d\n", ans1.size() + ans2.size() * 2 + 1);
        for (int x: ans1) {
            printf("%d ", x);
        }
        for (int x: ans2) {
            printf("%d %d ", x, -x);
        }
        printf("%d\n", ans3);
    }
    return 0;
}