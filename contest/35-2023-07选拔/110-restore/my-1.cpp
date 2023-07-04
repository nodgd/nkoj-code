#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int T, N, L, M, n;
int s[MAX_N], a[MAX_N];

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d%d", &L, &N, &M);
        s[0] = 1;
        long long n = 0;
        for (int i = 1; i <= L; i ++) {
            scanf("%d", &s[i]);
            if (s[i] < 0) s[i] = s[i - 1];
            if (s[i] < s[i - 1]) n = -1e18;
            n += M - s[i] + 1;
        }
        if (N < L || N > n) {
            printf("no\n");
        } else {
            n = 0;
            for (int i = 1; i <= L; i ++) {
                for (int t = min(M - s[i] + 1ll, N - n - (L - i)); t --; ) {
                    a[++ n] = s[i] + t;
                }
            }
            printf("yes\n");
            for (int i = 1; i <= N; i ++) {
                printf("%d%c", a[i], i < N ? ' ' : '\n');
            }
        }
    }
    return 0;
}