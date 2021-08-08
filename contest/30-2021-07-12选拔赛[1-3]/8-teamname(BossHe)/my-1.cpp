#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
char a[MAX_N], b[MAX_N];
int c[128];
long long ans;

int main() {
    scanf("%s%s", a, b + 1);
    N = strlen(a), M = strlen(b + 1);
    ans = 1ll * N * M;
    for (int i = 1; i < M; i ++) c[b[i]] ++;
    for (int i = 1; i < N; i ++) ans -= c[a[i]];
    printf("%lld\n", ans);
    return 0;
}