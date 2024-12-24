#include <bits/stdc++.h>

using namespace std;

const int MAX_Q = 100000 + 5;
const int MAX_N = 500 + 5;

int Q, N, M, ans[MAX_Q];
vector<pair<int,int>> q[MAX_N];
int f[2][MAX_N][MAX_N];

int main() {
    scanf("%d", &Q);
    for (int i = 1; i <= Q; i ++) {
        int n, m;
        scanf("%d%d", &n, &m);
        if (n == m) continue;
        N = max(N, n);
        M = max(M, m);
        q[m].push_back(make_pair(n, i));
    }
    for (int m = 1; m <= M; m ++) {
        for (int n = m + 1; n <= N; n ++) {
            f[m & 1][n][1] = f[~m & 1][n - 1][n - m + 1];
            for (int x = 2, y = 1; x <= n - m + 1; x ++) {
                static auto get = [&] (int y) {
                    return max(f[m & 1][n][y], f[m & 1][n - y][x - y]);
                };
                for (; y + 1 < n - m && y + 1 < x && get(y) > get(y + 1); y ++);
                f[m & 1][n][x] = 1 + get(y);
            }
        }
        for (int i = 0; i < q[m].size(); i ++) {
            int n = q[m][i].first, k = q[m][i].second;
            ans[k] = f[m & 1][n][n - m + 1];
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}

