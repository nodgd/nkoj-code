#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 99999997;

pair<int, int> a[MAX_N], b[MAX_N];
int n, c[MAX_N];
long long ans;

void merge_sort(int l, int r) {
    int m = (l + r) / 2;
    if (l < m) {
        merge_sort(l, m);
    }
    if (m + 1 < r) {
        merge_sort(m + 1, r);
    }
    static int cc[MAX_N];
    for (int i = l, j = m + 1, k = l; i <= m || j <= r; ) {
        if (i <= m && (j > r || c[i] <= c[j])) {
            cc[k ++] = c[i ++];
        } else {
            ans += m - i + 1;
            cc[k ++] = c[j ++];
        }
    }
    for (int i = l; i <= r; i ++) {
        c[i] = cc[i];
    }
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &a[i].first);
        a[i].second = i;
    }
    sort(a + 1, a + 1 + n);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &b[i].first);
        b[i].second = i;
    }
    sort(b + 1, b + 1 + n);
    for (int i = 1; i <= n; i ++) {
        c[a[i].second] = b[i].second;
    }
    merge_sort(1, n);
    printf("%lld\n", ans % P);
    return 0;
}