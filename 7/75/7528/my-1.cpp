#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_M = 100000 + 5;

int A, B, M, K;
int ea[MAX_M], eb[MAX_M];
int da[MAX_N], db[MAX_N];
int ma[MAX_N][MAX_N], mb[MAX_N][MAX_N], ec[MAX_N][MAX_N];

int main() {
    scanf("%d%d%d", &A, &B, &M);
    for (int i = 1; i <= M; i ++) {
        int u, v, p, q;
        scanf("%d%d", &u, &v);
        K = max(K, ++ da[ea[i] = u]);
        K = max(K, ++ db[eb[i] = v]);
        for (p = 1; p <= K && ma[u][p]; p ++);
        for (q = 1; q <= K && mb[v][q]; q ++);
        ma[u][p] = v, mb[v][q] = u;
        if (p == q) continue;
        while (1) {
            swap(mb[v][p], mb[v][q]);
            if (!(u = mb[v][q])) break;
            swap(ma[u][p], ma[u][q]);
            if (!(v = ma[u][p])) break;
        }
    }
    for (int u = 1; u <= A; u ++) {
        for (int p = 1; p <= K; p ++) {
            ec[u][ma[u][p]] = p;
        }
    }
    printf("%d\n", K);
    for (int i = 1; i <= M; i ++) {
        printf("%d%c", ec[ea[i]][eb[i]], i < M ? ' ' : '\n');
    }
    return 0;
}