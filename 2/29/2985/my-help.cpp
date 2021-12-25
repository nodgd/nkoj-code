#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;

const int MAX_N = 100000 + 5;

int N;
i64 A, B, C;
int f[MAX_N], vis[MAX_N];

int main() {
    A = 1;
    B = 2;
    C = 3;
    N = 20;
    for (int i = 1; i <= N; i ++) {
        int k = min(((i128)A * i + B) / C, (i128)i);
        for (int j = 1; j <= k; j ++) vis[f[i - j]] = i;
        for (int &j = f[i] = 0; vis[j] == i; j ++);
        printf("i=%d, k=%d, f=%d\n", i, k, f[i]);
    }
    return 0;
}