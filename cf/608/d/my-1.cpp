#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int INF32 = 999999999;

int N, M, K;
int a[MAX_N], b[MAX_N], c[MAX_N];
int eu[MAX_N];
vector<int> ec[MAX_N];
int sb[MAX_N], sc[MAX_N];
int f[MAX_N][MAX_N];

int main() {
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &a[i], &b[i], &c[i]);
    }
    for (int i = 1; i <= M; i ++) {
        int u, v;
        scanf("%d%d", &u, &v);
        eu[v] = eu[v] < u ? u : eu[v];
    }
    for (int i = 1; i <= N; i ++) {
        if (eu[i]) {
            ec[eu[i]].push_back(c[i]);
        } else {
            ec[i].push_back(c[i]);
        }
        sort(ec[i].begin(), ec[i].end(), greater<int>());
    }
    int S = K;
    int C = 0;
    f[0][K] = 0;
    for (int i = 1; i <= N; i ++) {
        if (S < a[i]) {
            printf("-1\n");
            return 0;
        }
        sb[i] = sb[i - 1] + b[i];
        sc[i] = sc[i - 1] + ec[i].size();
        for (int j = sb[i] - sc[i]; j <= sb[i]; j ++) {
            f[i][j] = -INF32;
            int sck = 0;
            for (int k = 0; k <= sc[i]; k ++) {
                int jj = j - b[i] - k;
                if (jj < 0 || jj < sb[i - 1] - sc[i - 1]) {
                    break;
                }
                if (k) {
                    sck += ec[i][k - 1];
                }
                if (f[i][j] < f[i - 1][j - b[i] - k] + sck) {
                    f[i][j] = f[i - 1][j - b[i] - k] + sck;
                }
            }
        }
        for (int j = 0; j <= sb[i]; j ++) {
            printf("%10d ", f[i][j]);
        }
        printf("\n");
    }
    int ans = -INF32;
    for (int j = max(sb[N] - N, 0); j <= sb[N]; j ++) {
        ans = max(ans, f[N][j]);
    }
    printf("%d\n", ans);
    return 0;
}