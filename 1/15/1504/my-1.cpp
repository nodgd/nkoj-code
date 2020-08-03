#include <bits/stdc++.h>

using namespace std;

int N;
pair<int,int> a[100000 + 5];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i].first, &a[i].second);
    }
    sort(a + 1, a + 1 + N);
    double ans = -1e9;
    for (int i = 1; i < N; i ++) {
        double k = 1.0 * (a[i + 1].second - a[i].second) / (a[i + 1].first - a[i].first);
        ans = max(ans, abs(k));
    }
    printf("%.1lf\n", ans);
    return 0;
}