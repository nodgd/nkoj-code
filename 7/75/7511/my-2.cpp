#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300 + 5;
const int P = 1000000007;

int N, M;
int f[2][MAX_N][MAX_N], ans;
vector<pair<int,int>> lim[MAX_N];

#define uadd(a, b) (a += b, a -= a >= P ? P : 0)

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int l, r, x;
        scanf("%d%d%d", &l, &r, &x);
        lim[r].push_back(make_pair(x, l));
    }
    f[1][0][0] = 3;
    for (int i = 1; i <= N; i ++) {
        for (int j = max(0, i - 1); j >= 0; j --) {
            for (int k = max(0, j - 1); k >= 0; k --) {
                int &t = f[i & 1][j][k];
                for (auto x: lim[i]) {
                    if (x.first == 1 && j >= x.second) t = 0;
                    if (x.first == 2 && j < x.second) t = 0;
                    if (x.first == 2 && k >= x.second) t = 0;
                    if (x.first == 3 && k < x.second) t = 0;
                    if (!t) break;
                }
                if (i < N && t) {
                    uadd(f[~i & 1][j][k], t);
                    uadd(f[~i & 1][i][k], t);
                    uadd(f[~i & 1][i][j], t);
                    t = 0;
                } else if (i == N && t) {
                    uadd(ans, t);
                }
            }
        }
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}