#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M;
int a[MAX_N], b[MAX_N];


int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        int l, r;
        scanf("%d%d", &l, &r);
        b[l] ++;
        b[r + 1] --;
    }
    for (int i = 1; i <= N; i ++) {
        b[i] += b[i - 1];
    }
    sort(b + 1, b + 1 + N);
    long long ans = 0;
    for (int i = 1; i <= N; i ++) {
        ans += 1ll * a[i] * b[i];
    }
    printf("%lld\n", ans);
    return 0;
}