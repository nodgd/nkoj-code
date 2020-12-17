#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;

const int MAX_TAB = 1000000 + 5;

i64 N, M, n;
i64 a[MAX_TAB];

void quick_sort(int l, int r) {
    int i = l, j = r;
    i64 m = a[l + r >> 1];
    while (i <= j) {
        for (; a[i] < m; i ++);
        for (; a[j] > m; j --);
        if (i <= j) {
            register i64 t;
            t = a[i], a[i] = a[j], a[j] = t;
            i ++, j --;
        }
    }
    if (l < j) quick_sort(l, j);
    if (i < r) quick_sort(i, r);
}
int binary_search(i64 v) {
    int l = 0, r = n - 1;
    while (l < r) {
        int mid = l + r >> 1;
        if (a[mid] < v) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return a[l] >> 20 == v >> 20 ? a[l] & 0xfffff : -1;
}

int main() {
    while (scanf("%lld", &N) == 1) {
        M = N << 1 | 1;
        n = min(sqrt(M), 5e5);
        i64 x = 1;
        for (int i = 0; i < n; i ++) {
            a[i] = x << 20 | i;
            x <<= 1, x -= x >= M ? M : 0;
        }
        quick_sort(0, n - 1);
        if (n > 1 && a[1] >> 20 == 1ll) {
            printf("%lld\n", a[1] & 0xfffff);
            continue;
        }
        i64 y = x;
        for (int i = 1; ; i ++) {
            int j = binary_search(y << 20 | 0);
            if (j >= 0) {
                printf("%lld\n", 1ll * i * n - j);
                break;
            }
            y = (i128) y * x % M;
        }
    }
    return 0;
}