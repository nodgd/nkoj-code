#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 500000 + 5;

int N, Q;
i64 a[MAX_N];

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        int l1, r1, l2, r2, l3, r3, k, res = -1;
        scanf("%d%d%d%d%d%d", &l1, &r1, &l2, &r2, &l3, &r3);
        for (k = 0; k <= r1 - l1 && k <= r3 - l3; k ++) {
            i64 b = a[l1 + k] ^ a[l2 + k], c = a[l3 + k];
            if (b != c) {
                res = b < c;
                break;
            }
        }
        if (res == -1) {
            res = k > r1 - l1 && k <= r3 - l3;
        }
        printf("%d ", k);
        printf(res ? "Yes\n" : "No\n");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}