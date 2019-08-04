#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 5000 + 5;

pair<int,int> a[MAX_N];

int main() {
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &a[i].first);
    }
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &a[i].second);
    }
    sort(a + 1, a + 1 + n);
    for (int i = n; i >= 1; i --) {
        printf("%d %d\n", a[i].first, a[i].second);
    }
    return 0;
}

