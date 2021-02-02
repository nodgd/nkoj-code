#include <bits/stdc++.h>

using namespace std;

int T, N, a[15];

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        long long x = 1, y = a[N];
        for (int i = N - 1; i >= 1; i --) {
            x += a[i] * y;
            swap(x, y);
        }
        printf("%lld/%lld\n", x, y);
    }
    return 0;
}