#include <cstdio>
#include <algorithm>

using namespace std;

int main() {
    const int MAX_N = 50 + 5;
    int N;
    long long a[MAX_N];
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    long long ans1 = a[N];
    for (int i = N - 1; i >= 1; i --) {
        ans1 = ans1 * a[i] + 1;
    }
    long long ans2 = a[1];
    for (int i = 2; i <= N; i ++) {
        ans2 = ans2 * a[i] + 1;
    }
    printf("%lld\n", ans2 - ans1);
    return 0;
}