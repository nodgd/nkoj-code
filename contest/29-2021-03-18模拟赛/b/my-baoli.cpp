#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const int P = 998244353;

int N;
int tson[MAX_N], tbro[MAX_N];
int inv[MAX_N];
int fath[MAX_N], dep[MAX_N], deg[MAX_N];
int son[MAX_N];
int ans_sum, ans_cnt;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
int calcul_dis2(int x, int y) {
    int d = 0;
    if (dep[x] < dep[y]) swap(x, y);
    for (; dep[x] > dep[y]; x = fath[x]) {
        d += x != son[fath[x]];
    }
    for (; x != y; x = fath[x], y = fath[y]) {
        d += x != son[fath[x]];
        d += y != son[fath[y]];
    }
    return d;
}
void calcul() {
    ans_cnt ++;
    // return;
    int res = 0;
    for (int x = 1; x <= N; x ++) {
        for (int y = x + 1; y <= N; y ++) {
            int d = calcul_dis2(x, y);
            res = (res + 1ll * d * d) % P;
        }
    }
    ans_sum += res;
    ans_sum -= ans_sum >= P ? P : 0;
}
void dfs(int u) {
    if (u > N) {
        calcul();
    } else if (deg[u] == 0) {
        dfs(u + 1);
    } else {
        for (son[u] = tson[u]; son[u]; son[u] = tbro[son[u]]) {
            dfs(u + 1);
        }
    }
}

int main() {
    scanf("%d", &N);
    inv[1] = 1;
    for (int i = 2; i <= N; i ++) {
        scanf("%d", &fath[i]);
        tbro[i] = tson[fath[i]];
        tson[fath[i]] = i;
        deg[fath[i]] ++;
        dep[i] = dep[fath[i]] + 1;
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    dfs(1);
    // printf("ans=%d,%d\n", ans_sum, ans_cnt);
    fprintf(stderr, "clock=%d ans=%d,%d\n", clock(), ans_sum, ans_cnt);
    ans_sum = 1ll * ans_sum * power_mod(ans_cnt, P - 2) % P;
    printf("%d\n", ans_sum);
    return 0;
}