#include <cstdio>

using namespace std;

const int MAX_N = 500000 + 5;

long long ans;
int a[MAX_N];

void merge_sort(int l, int r) {
    int m = (l + r) / 2;
    if (l < m) {
        merge_sort(l, m);
    }
    if (m + 1 < r) {
        merge_sort(m + 1, r);
    }
    static int b[MAX_N];
    for (int i = l, j = m + 1, k = l; i <= m || j <= r; ) {
        if (i <= m && (j > r || a[i] <= a[j])) {
            b[k ++] = a[i ++];
        } else {
            ans += m - i + 1;
            b[k ++] = a[j ++];
        }
    }
    for (int i = l; i <= r; i ++) {
        a[i] = b[i];
    }
}

int main() {
    int n;
    while (true) {
        scanf("%d", &n);
        if (n == 0) {
            break;
        }
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        ans = 0;
        merge_sort(1, n);
        printf("%lld\n", ans);
    }
    return 0;
}