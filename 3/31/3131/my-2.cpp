#include <bits/stdc++.h>

using namespace std;

/*
int decom(int n, int m) {
    if (m == 1 || n <= 1) return 1;
    if (n < m) return decom(n, n);
    return decom(n, m - 1) + decom(n - m, m);
}
*/

/*
//递归+记忆化
long long ans[10005][10005];
long long decom(int n, int m) {
    if (m == 1 || n <= 1) return 1;
    if (ans[n][m]) return ans[n][m];
    if (n < m) return ans[n][m] = decom(n, n);
    return ans[n][m] = decom(n, m - 1) + decom(n - m, m);
}
*/

long long ans[2005][2005];
long long decom(int n) {
    for (int j = 1; j <= n; j ++) {
        ans[0][j] = 1;
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            if (i == 1 || j == 1) ans[i][j] = 1;
            else if (i < j) ans[i][j] = ans[i][i];
            else ans[i][j] = ans[i][j - 1] + ans[i - j][j];
        }
    }
    return ans[n][n - 1];
}

int main() {
    int n;
    cin >> n;
    cout << decom(n) << endl;
    return 0;
}