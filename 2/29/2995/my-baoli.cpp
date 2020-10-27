#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200000 + 5;

int N, Ty;
int fath[MAX_N];
i64 dis[MAX_N], len[MAX_N], p[MAX_N], q[MAX_N], f[MAX_N];

int main() {
    scanf("%d%d", &N, &Ty);
    for (int i = 2; i <= N; i ++) {
        scanf("%d%lld%lld%lld%lld", &fath[i], &dis[i], &p[i], &q[i], &len[i]);
        dis[i] += dis[fath[i]];
        f[i] = 1e18;
        for (int j = fath[i]; j && dis[i] - dis[j] <= len[i]; j = fath[j]) {
            f[i] = min(f[i], f[j] + (dis[i] - dis[j]) * p[i] + q[i]);
        }
        printf("%lld\n", f[i]);
    }
    return 0;
}