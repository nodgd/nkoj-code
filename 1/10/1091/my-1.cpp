#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 500000 + 5;

int n, m;
int a[MAX_N];

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + n);
    for (int i = n; i >= n - m + 1; i --) {
        printf("%d%c", a[i], i > n - m + 1 ? ' ' : '\n');
    }
    return 0;
}