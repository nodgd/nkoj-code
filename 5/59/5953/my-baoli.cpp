#include <cstdio>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
int a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    long long ans = 0;
    for (int r = 1; r <= N; r ++) {
        int t = 999999999;
        for (int l = r; l >= 1; l --) {
            t = t > a[l] ? a[l] : t;
            ans += t;
        }
    }
    printf("%lld\n", ans);
    return 0;
}