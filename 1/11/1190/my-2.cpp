#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 100000 + 5;

int n, m;
int a[MAX_N];

bool binary_search(int x) {
    int l = 1, r = n, m;
    while (l < r) a[m = (l + r) / 2] < x ? l = m + 1 : r = m;
    return a[l] == x;
}

bool binary_search_2(int x) {
    int l = 1, r = n;
    while (l < r) {
        int m = (l + r + 1) / 2;
        if (a[m] <= x) {
            l = m;
        } else {
            r = m - 1;
        }
    }
    return a[l] == x;
}

int main() {
    int x, y;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + n);
    int ans = 0;
    for (int i = 1; i <= m; i ++) {
        scanf("%d%d", &x, &y);
        ans += binary_search(x) ? x * y : 0;
    }
    printf("%d\n", ans);
    return 0;
}