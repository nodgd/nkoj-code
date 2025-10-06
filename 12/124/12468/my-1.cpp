#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;

int T, N, a[MAX_N];

void run() {
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (a[j] - a[i] < 1ull << j - i) {
                a[j] = a[i];
            } else {
                i = j - 1;
                break;
            }
        }
    }
    for (int i = 2; i <= N; i ++) {
        if (a[i] != a[i - 1]) {
            a[i] = a[i] + a[i - 1] >> 1;
            a[i - 1] = a[i];
            break;
        }
    }
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        sort(a + 1, a + 1 + N);
        while (a[1] != a[N]) {
            run();
        }
        printf("%d\n", a[N]);
    }
    return 0;
}