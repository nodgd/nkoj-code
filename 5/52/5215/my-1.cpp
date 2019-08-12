#include <cstdio>
#include <algorithm>

using namespace std;

int main() {
    const int MAX_N = 1000 + 5;
    const int MAX_R = 100 + 5;
    int N, R;
    static int a[MAX_N], sum[MAX_R];
    scanf("%d%d", &N, &R);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        int k = (i - 1) % R + 1;
        sum[k] += a[i];
        ans += sum[k];
    }
    printf("%d\n", ans);
    return 0;
}