#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 1000000 + 5;

int a[MAX_N];

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + n);
    for (int i = 1; i <= n; i ++) {
        printf("%d%c", a[i], i < n ? ' ' : '\n');
    }
    return 0;
}