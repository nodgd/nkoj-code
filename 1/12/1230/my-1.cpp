#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 600000 + 5;

int N, M;
int a[MAX_N], s[MAX_N], g[MAX_N];


int main() {
    scanf("%d", &N);
    for (int i = 1, x; i <= N; i ++) {
        scanf("%d", &x);
        a[x] = i;
    }
    for (int i = 1, x; i <= N; i ++) {
        scanf("%d", &x);
        s[i] = a[x];
    }
    for (int i = 1; i <= N; i ++) {
        int j = upper_bound(g, g + M + 1, s[i]) - g;
        M = max(M, j);
        g[j] = s[i];
    }
    printf("%d\n", N - M);
    return 0;
}