#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, rk[MAX_N];

int main() {
    scanf("%d", &N), printf("%d\n", ++ N);
    for (int i = N, k = N; i >= 1; i -= 2, k --) rk[i] = k;
    for (int i = N - 1, k = 1; i >= 1; i -= 2, k ++) rk[i] = k;
    for (int i = 1; i <= N; i ++) printf("%d%c", rk[i], i < N ? ' ' : '\n');
    return 0;
}