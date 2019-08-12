#include <cstdio>
#include <algorithm>

using namespace std;

int main() {
    const int MAX_N = 1000000 + 5;
    int N;
    static pair<int, int> a[MAX_N];
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i].second, &a[i].first);
    }
    sort(a + 1, a + 1 + N);
    int r = -1, ans = 0;
    for (int i = 1; i <= N; i ++) {
        if (a[i].second >= r) {
            ans ++;
            r = a[i].first;
        }
    }
    printf("%d\n", ans);
    return 0;
}