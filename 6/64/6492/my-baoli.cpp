#include <bits/stdc++.h>

using namespace std;

typedef long long u64;

const int MAX_N = 100000000 + 5;

int N, M;
u64 a[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int k = 1; k <= M; k ++) {
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1) {
            for (int i = l; i <= r; i ++) {
                a[i] += i - l + 1;
            }
        } else {
            u64 res = 0;
            for (int i = l; i <= r; i ++) {
                res += a[i];
                a[i] = 0;
            }
            printf("%llu\n", res);
        }
    }
    return 0;
}