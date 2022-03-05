#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, cnt[10];

int main() {
    scanf("%d", &N);
    for (int i = 1, x; i <= N; i ++) {
        scanf("%d", &x);
        if (1 <= x && x <= 5) cnt[x] ++;
    }
    int x, y = -1;
    for (int i = 1; i <= 5; i ++) {
        if (y < cnt[i]) {
            y = cnt[i], x = i;
        }
    }
    printf("%d %d\n", x, y);
    return 0;
}