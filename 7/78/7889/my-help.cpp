#include <bits/stdc++.h>

using namespace std;

int main() {
    for (int n = 1; n <= 20; n ++) {
        for (int m = n; m <= 20; m ++) {
            printf("n=%d,m=%d: ", n, m);
            for (int k = 1; k <= n + m; k ++) {
                if (n % k + m % k >= k) {
                    printf("%d,", k);
                }
            }
            printf("\n");
        }
    }
    return 0;
}