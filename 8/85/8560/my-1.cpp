#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, K, a[MAX_N];

bool check(int t) {
    int k = 0;
    for (int i = 1; i <= N; i ++) {
        k += a[i] / t;
        if (k >= K) return true;
    }
    return false;
}

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    int l = 0, r = 1e8;
    while (l < r) {
        int mid = l + r + 1 >> 1;
        if (check(mid)) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    printf("%d\n", l);
    return 0;
}