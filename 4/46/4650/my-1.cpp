#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 250 + 5;
const int P = 10007;

int N, M, ans;
int a[MAX_N][MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x != y) {
            a[x][x] ++;
            a[y][x] += P - 1;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] %= P;
        }
    }
    ans = 1;
    for (int i = 2, k; i <= N; i ++) {
        for (k = i; k <= N && !a[k][i]; k ++);
        if (k > N) {
            ans = 0;
            break;
        }
        if (k != i) {
            for (int j = N; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
            ans = P - ans;
        }
        ans = ans * a[i][i] % P;
        k = power_mod(a[i][i], P - 2);
        for (int j = N; j >= i; j --) {
            a[i][j] = a[i][j] * k % P;
        }
        for (k = i + 1; k <= N; k ++) {
            if (a[k][i]) {
                int t = P - a[k][i];
                for (int j = N; j >= i; j --) {
                    a[k][j] = (a[k][j] + a[i][j] * t) % P;
                }
            }
        }
    }
    printf("%d\n", ans % P);
    return 0;
}