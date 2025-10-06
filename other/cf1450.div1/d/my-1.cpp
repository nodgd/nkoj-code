#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int T, N, ar[MAX_N];
int f[20][MAX_N], *a = f[0];
char ans[MAX_N];

int main() {
    scanf("%d", &T);
    while (T --) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
            ar[i] = a[i];
            ans[i] = '0';
        }
        sort(ar + 1, ar + 1 + N);
        int n = unique(ar + 1, ar + 1 + N) - ar - 1;
        ans[1] = '0' + (n == N && ar[1] == 1 && ar[n] == N);
        ans[N] = '0' + (ar[1] == 1);
        for (int j = 1; 1 << j <= N; j ++) {
            for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
                f[j][i] = min(f[j - 1][i], f[j - 1][i + (1 << j - 1)]);
            }
        }
        int l = 1, r = N, j = log2(N);
        for (int k = N - 1; k >= 2; k --) {
            if (a[l] != N - k && a[r] != N - k) break;
            a[l] == N - k ? l ++ : r --;
            j -= 1 << j > r - l + 1;
            int t = min(f[j][l], f[j][r - (1 << j) + 1]);
            ans[k] = '0' + (t == N - k + 1);
        }
        ans[N + 1] = '\n', ans[N + 2] = 0;
        printf(ans + 1);
    }
    return 0;
}