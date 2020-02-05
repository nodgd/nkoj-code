#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 150000 + 5;

int N, a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int k = 1; k <= N; k ++) {
        i64 ans = 0;
        for (int i = 1; i <= N; i ++) {
            if (a[i] <= k) {
                for (int j = i, x = 0; j <= N; j ++) {
                    if (a[j] <= k) {
                        ans += x <= a[i] || x <= a[j];
                        x = max(x, a[j]);
                    }
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}