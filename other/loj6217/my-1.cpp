#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, f[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1, a, b; i <= N; i ++) {
        scanf("%d%d", &a, &b);
        for (int j = N; j >= a; j --) {
            f[j] = max(f[j], f[j - a] + b);
        }
    }
    printf("%d\n", f[N]);
    return 0;
}