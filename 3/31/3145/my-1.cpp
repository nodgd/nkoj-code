#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;

int N, K;
int a[MAX_N];

bool check(int x) {
    int y = 0;
    for (int i = 1; i <= N && y <= x; i ++) {
        if (a[i] > x) {
            y += (a[i] - x - 1) / (K - 1) + 1;
        }
    }
    return y <= x;
}

int main() {
    scanf("%d%d", &N, &K);
    int l = 0, r = 0;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        r = r < a[i] ? a[i] : r;
    }
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}