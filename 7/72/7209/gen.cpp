#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int main() {
    srand(time(0));
    freopen("data/data3.in", "w", stdout);
    int N = 30000;
    i64 X = 1ll << 30;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        i64 x = ((i64)rand() << 45 | (i64)rand() << 30 | rand() << 15 | rand()) % X;
        printf("%lld%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        i64 x = ((i64)rand() << 45 | (i64)rand() << 30 | rand() << 15 | rand()) % X;
        printf("%lld%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}