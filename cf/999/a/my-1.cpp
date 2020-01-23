#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N, K, a[MAX_N], ans;

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N && a[i] <= K; i ++) {
        ans ++;
        a[i] = K + 1;
    }
    for (int i = N; i >= 1 && a[i] <= K; i --) {
        ans ++;
        a[i] = K + 1;
    }
    printf("%d\n", ans);
    return 0;
}