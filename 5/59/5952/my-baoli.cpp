#include <cstdio>

using namespace std;

const int MAX_N = 200000 + 5;
const int P = 1000000007;

int N;
int a[MAX_N], s[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        s[i] = (s[i - 1] + a[i]) % P;
    }
    long long ans = 0;
    for (int r = 1; r <= N; r ++) {
        for (int l = 0; l < r; l ++) {
            long long t = (s[r] - s[l] + P) % P;
            ans = (ans + t * t) % P;
        }
    }
    printf("%lld\n", ans);
    return 0;
}