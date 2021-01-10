#include <bits/stdc++.h>

using namespace std;

const int MAX_T = 10000 + 5;
const int MAX_N = 30000000 + 5;

int T, N;
int n[MAX_T], ans[MAX_N];

int main() {
    scanf("%d", &T);
    for (int i = 1; i <= T; i ++) {
        scanf("%d", &n[i]);
        N = max(N, n[i]);
    }
    for (register int i = 1; i * 3 <= N; i ++) {
        for (register int j = i << 1; j + i <= N; j += i << 1) {
            if ((i & j) == 0) {
                ans[j + i] ++;
            }
        }
    }
    for (register int i = 1; i <= N; i ++) {
        ans[i] += ans[i - 1];
    }
    for (int i = 1; i <= T; i ++) {
        printf("%d\n", ans[n[i]]);
    }
    return 0;
}