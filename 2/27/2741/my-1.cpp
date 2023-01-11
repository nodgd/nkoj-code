#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 100 + 5;
const int F = 10000, MAX_F = F + 5;

int N, M;
char name1[25], name2[25];
int a[MAX_N], b[MAX_N], f[MAX_F];

int main() {
    while (scanf("%d%d", &N, &M) == 2) {
        scanf("%s%s", name1, name2);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        f[0] = 0;
        for (int i = 1; i <= F; i ++) {
            f[i] = -1e9;
        }
        int b1 = 1e9;
        for (int i = 1; i <= M; i ++) {
            scanf("%d", &b[i]);
            b1 = min(b1, b[i]);
            for (int j = b[i]; j <= F; j ++) {
                f[j] = max(f[j], f[j - b[i]] + 1);
            }
        }
        int res = 0, bad = 0;
        for (int i = 1; i <= N; i ++) {
            int t = max(0, (a[i] - F + b1 - 1) / b1);
            t += f[a[i] - t * b1];
            bad |= t <= 0;
            res ^= t;
        }
        printf("%s\n", bad || !res ? name2 : name1);
    }
    return 0;
}