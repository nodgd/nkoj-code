#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 300000 + 5;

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
    a[++ N] = 0x7fffffff;
    for (int i = 1; i <= M; i ++) {
        int x, ans = -1;
        scanf("%d", &x);
        int j = binary_search(x);
        if (j == N || (j > 1 && x - a[j - 1] <= a[j] - x)) {
            j --;
        }
        printf("%d%c", a[j], i < M ? ' ' : '\n');
    }
    return 0;
}