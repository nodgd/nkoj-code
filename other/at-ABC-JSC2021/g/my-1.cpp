#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300 + 5;
const int P = 1000000007;

int N;
int a[MAX_N][MAX_N];
int n, id[MAX_N], fath[MAX_N];
int ans, b[MAX_N][MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
            if (i < j && a[i][j] == 1) {
                int x = get_fath(i);
                int y = get_fath(j);
                if (x == y) {
                    printf("0\n");
                    return 0;
                }
                fath[x] = y;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        get_fath(i);
        if (i == fath[i]) {
            id[i] = ++ n;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (a[i][j] == -1) {
                int x = id[get_fath(i)];
                int y = id[get_fath(j)];
                if (x != y) {
                    b[x][x] ++;
                    b[x][y] --;
                    b[y][x] --;
                    b[y][y] ++;
                }
            }
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            // printf("%d ", b[i][j]);
            b[i][j] += b[i][j] < 0 ? P : 0;
        }
        // printf("\n");
    }
    n --;
    ans = 1;
    for (int i = 1, k; i <= n; i ++) {
        for (k = i; k <= n && b[k][i] == 0; k ++);
        if (k > n) {
            ans = 0;
            break;
        }
        for (int j = n; j >= i; j --) {
            swap(b[i][j], b[k][j]);
        }
        ans = 1ll * ans * b[i][i] % P;
        int t = power_mod(b[i][i], P - 2);
        for (int j = n; j >= i; j --) {
            b[i][j] = 1ll * b[i][j] * t % P;
        }
        for (k = i + 1; k <= n; k ++) {
            t = P - b[k][i];
            for (int j = n; j >= i; j --) {
                b[k][j] = (b[k][j] + 1ll * b[i][j] * t) % P;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}