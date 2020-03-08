#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;

int N, M, h[MAX_N];
i64 w[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 0; i <= N; i ++) {
        scanf("%d", &h[i]);
        w[i] = 1;
    }
    scanf("%d", &M);
    while (M --) {
        int k, v0, vx, vy, vm;
        scanf("%d%d%d%d%d", &k, &v0, &vx, &vy, &vm);
        int max_v = v0;
        i64 sum_w = w[k];
        while (k < N && 0 < v0 && v0 < vm) {
            v0 += h[k] > h[k + 1] ? vx : -vy;
            v0 = v0 > vm ? vm : v0 < 0 ? 0 : v0;
            max_v = max_v < v0 ? v0 : max_v;
            sum_w += w[++ k];
        }
        w[k] += max_v;
        printf("%lld\n", sum_w);
    }
    return 0;
}