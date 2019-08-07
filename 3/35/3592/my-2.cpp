#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= M; i ++) {
        int k;
        scanf("%d", &k);
        int ans = upper_bound(a + 1, a + 1 + N, k) - lower_bound(a + 1, a + 1 + N, k);
        //int ans = lower_bound(a + 1, a + 1 + N, k + 1) - lower_bound(a + 1, a + 1 + N, k);
        printf("%d\n", ans);
    }
    return 0;
}