#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N];

int binary_search(int x) {
    int l = 1, r = N;
    while (l < r) {
        int m = (l + r) / 2;
        if (a[m] < x) {
            l = m + 1;
        } else {
            r = m;
        }
    }
    return l;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        a[i] -= i;
    }
    a[++ N] = 0x7fffffff;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d", &x);
        y = binary_search(x + 1) - binary_search(x);
        printf("%d\n", y);
    }
    return 0;
}