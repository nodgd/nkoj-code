#include <bits/stdc++.h>

using namespace std;

char s[1024][1025];
void solve(int n, int x, int y, char c) {
    if (n == 0) {
        s[x][y] = '#';
    } else {
        int m = pow(2, n - 1);
        solve(n - 1, x, y, '_');
        solve(n - 1, x + m, y, c);
        solve(n - 1, x, y + m, c);
        for (int i = 0; i < m; i ++) {
            for (int j = 0; j < m; j ++) {
                s[x + m + i][y + m + j] = c;
            }
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);
    solve(n, 0, 0, '.');
    n = pow(2, n);
    for (int i = 0; i < n; i ++) {
        printf("%s\n", s[i]);
    }
    return 0;
}