#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int T, N;
int f[MAX_N][3], g[MAX_N][3];
vector<int> p[MAX_N][3];

bool solve() {
    int n[3] = {}, q[3] = {};
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            if (f[i][j] % 3) {
                return false;
            } else if (f[i][j]) {
                p[f[i][j] / 3][j].push_back(i);
                q[j] = i;
            }
        }
    }
    if (!q[0] || !q[1] || !q[2]) {
        return false;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            n[j] = p[i][j].size();
        }
        if (n[0] != n[1] || n[1] != n[2] || n[0] % i) {
            return false;
        }
        for (int jj = 0; jj < n[0]; jj += i) {
            for (int j = jj; j < jj + i; j ++) {
                g[p[i][0][j]][0] = p[i][1][j];
                g[p[i][1][j]][1] = p[i][2][j];
                g[p[i][2][j]][2] = p[i][0][j + 1 < jj + i ? j + 1 : jj];
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            if (!f[i][j]) {
                g[i][j] = q[j < 2 ? j + 1 : 0];
            }
        }
    }
    return true;
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d%d%d", &f[i][0], &f[i][1], &f[i][2]);
        }
        if (solve()) {
            printf("Yes\n");
            for (int i = 1; i <= N; i ++) {
                printf("%d %d %d\n", g[i][0], g[i][1], g[i][2]);
            }
        } else {
            printf("No\n");
        }
        for (int i = 1; i <= N; i ++) {
            p[i][0].clear();
            p[i][1].clear();
            p[i][2].clear();
        }
    }
    return 0;
}