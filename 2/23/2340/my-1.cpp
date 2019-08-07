#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;

int N, K;
int a[MAX_N];
double s[MAX_N];

bool check(double x) {
    s[0] = 0;
    double min_s = 1e100;
    for (int i = 1; i <= N; i ++) {
        s[i] = s[i - 1] + a[i] - x;
        if (i >= K && min_s > s[i - K]) {
            min_s = s[i - K];
        }
        if (min_s <= s[i]) {
            return true;
        }
    }
    return false;
}

int main() {
    scanf("%d%d", &N, &K);
    double l = 1e100, r = -1e100;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        l = l > a[i] ? a[i] : l;
        r = r < a[i] ? a[i] : r;
    }
    while (r - l > 1e-6) {
        double mid = (l + r) * 0.5;
        if (check(mid)) {
            l = mid;
        } else {
            r = mid;
        }
    }
    printf("%d\n", (int)(r * 1000));
    return 0;
}