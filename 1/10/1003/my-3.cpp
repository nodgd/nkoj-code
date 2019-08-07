#include <cstdio>
#include <utility>
#include <algorithm>

const int MAX_N = 5000 + 5;

int n;
std::pair < int, int > a[MAX_N];

int main() {
    scanf("%d", &n);
    for(int i = 1; i <= n; i ++) {
        scanf("%d", &a[i].first);
    }
    for(int i = 1; i <= n; i ++) {
        scanf("%d", &a[i].second);
    }
    std::sort(a + 1, a + 1 + n);
    for (int i = n; i >= 1; i --) {
        printf("%d %d\n", a[i].first, a[i].second);
    }
    return 0;
}