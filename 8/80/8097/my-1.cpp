#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 100000 + 5;

int N, D;
int a[MAX_N], fp[MAX_N][10];
f64 b[MAX_N], f[MAX_N][10];
vector<int> ans;

int main() {
    scanf("%d%d", &N, &D);
    for (int j = 0; j < 10; j ++) {
        f[0][j] = -1e7;
    }
    f[0][1] = 0;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        b[i] = log(a[i]);
        for (int j = 0; j < 10; j ++) {
            f[i][j] = f[i - 1][j];
            fp[i][j] = j;
        }
        for (int j = 0; j < 10; j ++) {
            int jj = j * a[i] % 10;
            if (f[i][jj] < f[i - 1][j] + b[i]) {
                f[i][jj] = f[i - 1][j] + b[i];
                fp[i][jj] = j;
            }
        }
    }
    if (f[N][D] < 0) {
        printf("-1\n");
        return 0;
    }
    for (int i = N; i >= 1; i --) {
        int j = fp[i][D];
        if (f[i][D] >= f[i - 1][j] + b[i] - 1e-6) {
            ans.push_back(a[i]);
        }
        D = j;
    }
    if (ans.size() == 0) {
        printf("-1\n");
        return 0;
    }
    printf("%d\n", (int)ans.size());
    for (int i = 0; i < (int)ans.size(); i ++) {
        printf("%d ", ans[i]);
    }
    printf("\n");
    return 0;
}