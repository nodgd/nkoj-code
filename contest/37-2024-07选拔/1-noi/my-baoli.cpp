#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, Q;
int ar[MAX_N], ac[MAX_N], as[MAX_N];
int n, s[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &ar[i], &ac[i], &as[i]);
    }
    scanf("%d", &Q);
    for (int j = 1; j <= Q; j ++) {
        int x, y, t, k;
        scanf("%d%d%d%d", &x, &y, &t, &k);
        n = 0;
        for (int i = 1; i <= M; i ++) {
            if (x <= ar[i] && y <= ac[i] && ar[i] + ac[i] < x + y + t) {
                s[++ n] = as[i];
            }
        }
        if (n < k) {
            printf("-1\n");
        } else {
            nth_element(s + 1, s + n - k + 1, s + n + 1);
            printf("%d\n", s[n - k + 1]);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}