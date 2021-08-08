// vector暴力存集合 暴力去重
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;
const int MAX_N2 = 3000 * 3000 + 5;

int N, M, K, ans;
char a[MAX_N][MAX_N];
int b[MAX_N][MAX_N];
vector<int> s[MAX_N2];

int check_eq(const vector<int> &x, const vector<int> &y) {
    if (x.size() != y.size()) return 0;
    int n = x.size();
    for (int i = 0; i < n; i ++) {
        if (x[i] != y[i]) return 0;
    }
    return 1;
}
int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] == '#') {
                b[i][j] = ++ K;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            vector<int> &sij = s[(i - 1) * M + j];
            for (int k = 1; k < i; k ++) {
                if (b[k][j]) sij.push_back(b[k][j]);
            }
            for (int k = 1; k <= M; k ++) {
                if (b[i][k]) sij.push_back(b[i][k]);
            }
            for (int k = i + 1; k <= N; k ++) {
                if (b[k][j]) sij.push_back(b[k][j]);
            }
        }
    }
    sort(s + 1, s + 1 + N * M);
    ans = 1;
    for (int i = 2; i <= N * M; i ++) {
        ans += s[i - 1] != s[i];
    }
    printf("%d\n", ans);
    return 0;
}