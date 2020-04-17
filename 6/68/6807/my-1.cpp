#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;

int N;
int fath[MAX_N], son[MAX_N], bro[MAX_N];
int a[MAX_N], A, aa[MAX_N];
long long f[MAX_N][MAX_N];  //f[u][i]   节点u的b[u]设置为离散化后的i，子树总代价

void dp(int u) {
    for (int i = 1; i <= A; i ++) {
        f[u][i] = abs(aa[a[u]] - aa[i]);    //状态初值=自己的代价
    }
    for (int v = son[u]; v; v = bro[v]) {
        dp(v);
        for (int i = 1; i <= A; i ++) {
            f[u][i] += f[v][i];     //儿子的状态f[v][..]已经是前缀最小值了
        }
    }
    for (int i = 2; i <= A; i ++) {
        f[u][i] = min(f[u][i], f[u][i - 1]);//把u节点的状态f[u][..]也变成前缀最小值
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 2; i <= N; i ++) {
        scanf("%d", &fath[i]);
        bro[i] = son[fath[i]];
        son[fath[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        aa[i] = a[i];
    }
    sort(aa + 1, aa + 1 + N);
    A = unique(aa + 1, aa + 1 + N) - aa - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(aa + 1, aa + 1 + N, a[i]) - aa;
    }
    dp(1);
    printf("%lld\n", f[1][A]);
    return 0;
}