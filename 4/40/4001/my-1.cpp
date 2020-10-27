#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int P = 1000000007;

int N, M, n;
int afa[MAX_N], aop[MAX_N];
int nfa[MAX_N], nid[MAX_N];
int bfa[MAX_N], bson[MAX_N], bbro[MAX_N];
int siz[MAX_N], hei[MAX_N], f[MAX_N][MAX_N];
int c[MAX_N][MAX_N];

int get_nfath(int i) {
    return nfa[i] == i ? i : nfa[i] = get_nfath(nfa[i]);
}

int multi4(int a, int b, int c, int d) {
    return 1ll * a * b % P * c % P * d % P;
}

void dp(int u) {
    int s = bson[u], b = bbro[u];
    if (s) dp(s);
    if (b) dp(b);
    siz[u] = siz[s] + siz[b] + 1;
    hei[u] = max(hei[s] + 1, hei[b]);
    for (int k = hei[u]; k <= siz[u]; k ++) {
        int fuk = 0;
        for (int ks = hei[s]; ks <= siz[s] && ks < k; ks ++) {
            for (int kb = max(hei[b], k - 1 - ks); kb <= siz[b] && kb <= k; kb ++) {
                if (kb + ks + 1 >= k) {
                    fuk += multi4(f[s][ks], f[b][kb], c[k][ks + 1], c[ks + 1][kb - (k - 1 - ks)]);
                    fuk -= fuk >= P ? P : 0;
                }
            }
        }
        f[u][k] = fuk;
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        nfa[i] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        char op[5];
        scanf("%d%s%d", &x, op, &y);
        afa[y] = x;
        aop[y] = op[0];
        if (op[0] == '=') {
            x = get_nfath(x);
            y = get_nfath(y);
            nfa[y] = x;
        }
    }
    for (int i = 1; i <= N; i ++) {
        int j = afa[i], t = aop[i] == '<';
        for (int k = 1; k <= N && j && j != i; k ++) {
            t += aop[j] == '<';
            j = afa[j];
        }
        if (j == i && t != 0) {
            printf("0\n");
            return 0;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (nfa[i] == i) {
            nid[i] = ++ n;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (aop[i] == '<') {
            int x = nid[get_nfath(afa[i])];
            int y = nid[get_nfath(i)];
            bfa[y] = x;
            bbro[y] = bson[x];
            bson[x] = y;
        }
    }
    for (int i = 1; i <= n; i ++) {
        if (!bfa[i]) {
            bfa[i] = n + 1;
            bbro[i] = bson[n + 1];
            bson[n + 1] = i;
        }
    }
    for (int i = 0; i <= n; i ++) {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    int rt = bson[n + 1], ans = 0;
    f[0][0] = 1;
    dp(rt);
    for (int k = hei[rt]; k <= siz[rt]; k ++) {
        ans += f[rt][k];
        ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}