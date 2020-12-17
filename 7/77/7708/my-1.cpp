#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N, M;
int b[MAX_N];
pair<int,int> c[MAX_N];
int f[MAX_N], ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &b[i]);
        b[i] += b[i - 1];
    }
    scanf("%d", &M);
    if (N > 2000 || M > 2000) return -1;
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d", &c[i].first, &c[i].second);
    }
    sort(c + 1, c + 1 + M);
    for (int i = 1; i <= M; i ++) {
        int l = c[i].first, r = c[i].second;
        for (int j = 0; j < l; j ++) {
            f[r] = max(f[r], f[j] + l - 1 - j - b[l - 1] + b[j] + b[r] - b[l - 1]);
        }
        for (int j = l; j <= r; j ++) {
            f[r] = max(f[r], f[j] + b[r] - b[j]);
        }
    }
    for (int j = 0; j <= N; j ++) {
        ans = max(ans, f[j] + N - j - b[N] + b[j]);
    }
    printf("%d\n", N - ans);
    return 0;
}