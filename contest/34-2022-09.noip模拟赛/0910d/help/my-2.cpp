#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int INF32 = 1e9;

int N, Q, d[MAX_N], a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &d[i]);
        a[i] = a[i - 1] + d[i];
    }
    scanf("%d", &Q);
    for (int i = 1; i <= Q; i ++) {
        int y, p = -1, m = -INF32;
        scanf("%d", &y);
        for (int j = N; j >= 0; j --) {
            m = max(m, a[j]);
            if (a[j] <= a[N] - y) {
                p = j;
                break;
            }
        }
        int hmin = m - a[N] + y;
        if (p == -1) {
            printf("-1\n");
        } else if (a[p] < a[N] - y) {
            printf("[%d,%d]\n", hmin, hmin);
        } else {
            int pp = -1, mm = -INF32;
            for (int j = p; j >= 0; j --) {
                mm = max(mm, a[j]);
                if (a[j] < a[N] - y) {
                    pp = j;
                    break;
                }
            }
            if (pp == -1) {
                printf("[%d,inf]\n", hmin);
            } else if (mm < m) { 
                printf("[%d,%d]\n", hmin, hmin);
            } else {
                int hmax = mm - a[N] + y;
                printf("[%d,%d]\n", hmin, hmax);
            }
        }
    }
    return 0;
}