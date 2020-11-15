#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;
const int P = 1000000009;

int N, M;
int a[MAX_N];
int fib[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    fib[0] = 0, fib[1] = 1;
    for (int i = 2; i <= N; i ++) {
        fib[i] = fib[i - 1] + fib[i - 2];
        fib[i] -= fib[i] >= P ? P : 0;
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    while (M --) {
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1) {
            for (int i = l; i <= r; i ++) {
                a[i] += fib[i - l + 1];
                a[i] -= a[i] >= P ? P : 0;
            }
        } else {
            long long res = 0;
            for (int i = l; i <= r; i ++) {
                res += a[i];
            }
            printf("%lld\n", res % P);
        }
    }
    return 0;
}