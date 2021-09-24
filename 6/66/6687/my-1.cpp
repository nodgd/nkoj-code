#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int MAX_A = 2000000 + 5;

int N, M, A, a[MAX_N], c[MAX_A];
unsigned int f[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        A = max(A, abs(a[i]));
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            int t = A - a[i] - a[j];
            f[i][j] = 0 <= t && t <= A + A ? c[t] : 0;
            c[a[j] + A] ++;
        }
        for (int j = N; j > i; j --) {
            c[a[j] + A] --;
        }
    }
    for (int i = N; i >= 1; i --) {
        for (int j = i + 1; j <= N; j ++) {
            f[i][j] = f[i][j] + f[i + 1][j] + f[i][j - 1] - f[i + 1][j - 1];
        }
    }
    for (int i = 1, l, r; i <= M; i ++) {
        scanf("%d%d", &l, &r);
        printf("%u\n", f[l][r]);
    }
    return 0;
}