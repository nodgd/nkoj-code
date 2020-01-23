#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    int b = a[1], ans = -1;
    for (int i = 2; i <= N; i ++) {
        ans = a[i] > b && ans < a[i] - b ? a[i] - b : ans;
        b = b > a[i] ? a[i] : b;
    }
    printf("%d ", ans);
    b = a[N], ans = -1;
    for (int i = N - 1; i >= 1; i --) {
        ans = a[i] > b && ans < a[i] - b ? a[i] - b : ans;
        b = b > a[i] ? a[i] : b;
    }
    printf("%d\n", ans);
    return 0;
}