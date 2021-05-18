#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, R, a[MAX_N];

int main() {
    scanf("%d%d%d", &N, &M, &R);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1, t = 0; i <= N; i ++) {
        if (a[i] - t > M) t = a[i] - M;
        if (a[i] - t < 0) return printf("dead\n%d\n", i - 1), 0;
        t += R;
    }
    printf("alive\n");
    return 0;
}