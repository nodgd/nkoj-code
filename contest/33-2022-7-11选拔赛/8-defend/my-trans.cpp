#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int M, N, L, LG, ans;
int x[MAX_N];
map<int,int> y;
int f[MAX_N][20];
char opt[20];

int main() {
    scanf("%d%d", &M, &L);
    fprintf(stderr, "%d %d\n", M, L);
    x[0] = 2e9, y[x[0]] = 0;
    for (int i = 1, p; i <= M; i ++) {
        scanf("%s%d", opt, &p);
        // p ^= ans;
        fprintf(stderr, "%s %d\n", opt, p ^ ans);
        p = -p;
        if (opt[0] == 'a') {
            x[++ N] = p, y[p] = N;
            f[N][0] = y.upper_bound(p + L)->second;
            for (int j = 1; ; j ++) {
                f[N][j] = f[f[N][j - 1]][j - 1];
                if (!f[N][j]) break;
                LG = max(LG, j);
            }
        } else {
            ans = 0;
            int k = N;
            for (int j = LG; j >= 0; j --) {
                if (x[f[k][j]] < p) {
                    ans += 1 << j;
                    k = f[k][j];
                }
            }
            ans += x[k] < p;
            printf("%d\n", ans);
        }
    }
    return 0;
}