#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;

typedef unsigned long long u64;

int N;
u64 ans, Half;
u64 m[MAX_N];
u64 fac[MAX_N];

void dfs(int k, u64 c, u64 L, u64 R) {
    printf("k = %d, L = %llu, R = %llu\n", k, L, R);
    if (L >= Half) {
        u64 t = k;
        for (int i = 0; i < N; i ++) {
            t -= (c >> i + i & 3) == 2;
        }
        t = fac[k] * (1ull << t);
        ans += t;
        printf("ans += %llu : %llu\n", t, ans);
        return;
    }
    for (int i = 0; i < N; i ++) {
        if (c >> i + i & 3) {
            dfs(k - 1, c - (1ull << i + i), L + m[i], R);
            if (L >= R + m[i]) {
                dfs(k - 1, c - (1ull << i + i), L, R + m[i]);
            }
        }
    }
}

int main() {
    scanf("%d", &N);
    u64 c = 0;
    Half = 0;
    for (int i = 0; i < N; i ++) {
        c |= 2ull << i + i;
        m[i] = i == 0 ? 1 : m[i - 1] * 3;
        Half += m[i];
    }
    fac[0] = 1;
    for (int i = 1; i <= N + N; i ++) {
        fac[i] = fac[i - 1] * i;
    }
    ans = 0;
    dfs(N + N, c, 0, 0);
    printf("%llu\n", ans);
    return 0;
}