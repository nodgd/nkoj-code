#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, K, x, y;
    int yl = 1e9, yr = -1e9;
    scanf("%d", &N);
    for (int i = 1; i < N; i ++) {
        scanf("%d%d", &x, &y);
    }
    scanf("%d", &K);
    for (int i = 1; i <= K; i ++) {
        scanf("%d%d", &x, &y);
        yl = min(y, yl);
        yr = max(y, yr);
    }
    printf("%d %d\n", yl, yr);
    return 0;
}