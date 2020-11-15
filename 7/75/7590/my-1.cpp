#include <bits/stdc++.h>

using namespace std;

int A, B, M, Q;
int bn, b[35];

int main() {
    scanf("%d%d%d", &A, &B, &M);
    for (int i = 1, x; i <= A + B; i ++) {
        scanf("%d", &x), x ^= 1 << 30;
        for (int j = 0; j < bn && x; j ++) {
            x = min(x, x ^ b[j]);
        }
        x ? b[bn ++] = x : 0;
    }
    for (int i = 1, u, v; i <= M; i ++) {
        scanf("%d%d", &u, &v);
    }
    scanf("%d", &Q);
    for (int i = 1, u, v, x; i <= Q; i ++) {
        scanf("%d%d%d", &u, &v, &x);
        x ^= (u <= A && v > A || u <= A && v > A) << 30;
        for (int j = 0; j < bn; j ++) {
            x = max(x, x ^ b[j]);
        }
        printf("%d\n", x ^ 1 << 30);
    }
    return 0;
}