#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 2000 + 5;
const int P = 100000007;

int N, M, K;
set<pair<int, int>> s;

inline int power_mod(int a, int b) {
    int c = 1;
    while (b > 0) {
        if (b & 1) {
            c = 1ll * c * a % P;
        }
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        x = min(x, N - 1 - x);
        y = min(y, N - 1 - y);
        if (x > y) {
            swap(x, y);
        }
        s.insert(make_pair(x, y));
    }
    int n = N + 1 >> 1;
    n = n * (n + 1) >> 1;
    n -= s.size();
    n = power_mod(K, n);
    printf("%d\n", n);
    return 0;
}