#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M;
int p[MAX_N], c[MAX_N], cp[MAX_N], sp[MAX_N], f[MAX_N], mf[MAX_N];
// p[x]: 与x邻的节点编号min         sp[x]: p[x]的后缀最小值
// cp[x]: y>=x且p[y]<x的有几个     c[]树状数组用来计数
// f[x]: 如果编号x~n划为dis相等的最后一段，代价最小是多少
//       f[i] = f[j] - cp[i] 其中 j<=sp[i] 用前缀最小值mf[]优化   初值f[2]=cp[2]

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        p[i] = sp[i] = i;
    }
    for (int i = 1, x, y; i <= M; i ++) {
        scanf("%d%d", &x, &y);
        p[x] = min(p[x], y);
        p[y] = min(p[y], x);
    }
    for (int i = N; i >= 1; i --) {
        sp[i] = i == N ? p[i] : min(p[i], sp[i + 1]);
        for (int j = p[i]; j <= N; j += j & -j) c[j] ++;
        for (int j = i - 1; j >= 1; j -= j & -j) cp[i] += c[j];
    }
    mf[1] = 1e9, mf[2] = f[2] = N - 1 - cp[2];
    for (int i = 3; i <= N; i ++) {
        f[i] = sp[i] == i ? f[i - 1] : mf[sp[i]] - cp[i];
        mf[i] = min(mf[i - 1], f[i]);
    }
    printf("%d\n", mf[N]);
    return 0;
}