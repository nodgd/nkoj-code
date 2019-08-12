#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 100000 + 5;

int N, P, Q;
int a[MAX_N], b[MAX_N], c[MAX_N], d[MAX_N];

bool check(long long x) {
    int n = 0;
    for (int i = 1; i <= N; i ++) {
        if (1ll * ((a[i] - 1) / c[i] + 1) * b[i] <= x) {
            continue;
        }
        long long t = a[i] - x / b[i] * c[i];
        if (t > 0) {
            d[++ n] = t;
        }
    }
    if (n <= P) {
        return true;
    }
    nth_element(d + 1, d + 1 + n - P, d + 1 + n);
    int q = Q;
    for (int i = 1; i <= n - P && q >= 0; i ++) {
        q -= d[i];
    }
    return q >= 0;
}

int main() {
    scanf("%d%d%d", &N, &P, &Q);
    long long l = 0, r = 0;
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &a[i], &b[i], &c[i]);
        long long t = 1ll * ((a[i] - 1) / c[i] + 1) * b[i];
        r = r < t ? t : r;
    }
    while (l < r) {
        long long mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%lld\n", l);
    return 0;
}