#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 234567 + 5;
const int P = 998244353, g = 3;

int N, A, B;
int ans, ans_pub, ans_item[MAX_N];
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int fath[MAX_N], siz[MAX_N];
int M, c[MAX_N];

void dfs_init(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_init(v, u);
            siz[u] += siz[v];
        }
    }
}

inline int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}

int main() {
    scanf("%d%d%d", &N, &A, &B);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dfs_init(B, 0);
    for (int u = A; u; u = fath[u]) {
        c[++ M] = siz[u];
        siz[u] = 0;
    }
    printf("M=%d\n");
    printf("c=");
    for (int i = 0; i <= M; i ++) printf("%d,", c[i]);
    printf("\n");
    //算答案的公共部分
    ans_pub = 2;
    for (int i = 1; i <= N; i ++) { //不在A,B路径上的点
        if (siz[i]) {
            ans_pub = 1ll * ans_pub * siz[i] % P;
        }
    }
    ans_pub = power_mod(ans_pub, P - 2);
    for (int i = 1; i <= N; i ++) {
        ans_pub = 1ll * ans_pub * i % P;
    }
    for (int k = 0; k <= M; k ++) {
        int t = 1;
        for (int i = 0; i <= M; i ++) {
            if (i < k) {
                t = 1ll * t * (c[k] - c[i]) % P;
            } else if (i > k) {
                t = 1ll * t * (c[i] - c[k]) % P;
            }
        }
        printf("t=%d\n", t);
        ans += power_mod(t, P - 2);
        ans -= ans >= P ? P : 0;
    }
    ans = 1ll * ans * ans_pub % P;
    printf("%d\n", ans);
    return 0;
}