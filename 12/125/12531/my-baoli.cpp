#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const int INF32 = 1e9;

int N, Q;
int trs[MAX_N], trb[MAX_N], dep[MAX_N];
int val[MAX_N], f[MAX_N][2];

void dp(int u, int d) {
    f[u][0] = 0, f[u][1] = val[u];
    if (!d) return;
    for (int v = trs[u]; v; v = trb[v]) {
        dp(v, d - 1);
        f[u][0] += max(f[v][0], f[v][1]);
        f[u][1] += f[v][0];
    }
}

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = 2, j; i <= N; i ++) {
        scanf("%d", &j);
        trb[i] = trs[j], trs[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &val[i]);
    }
    for (int i = 1, x, d; i <= Q; i ++) {
        if (i % max(1, Q / 20) == 0) fprintf(stderr, "baoli: i=%d\n", i); 
        scanf("%d%d", &x, &d);
        dp(x, d);
        printf("%d\n", max(f[x][0], f[x][1]));
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}