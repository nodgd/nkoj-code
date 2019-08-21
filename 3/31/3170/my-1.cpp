#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20 + 5;

int n, m;
int a[MAX_N][MAX_N];

int find_way(int x, int y) {
    if (a[x][y] == 1) {
        return 0;
    } else if (x == n && y == m) {
        return 1;
    } else {
        int res = 0;
        if (x + 1 <= n) res += find_way(x + 1, y);
        if (y + 1 <= m) res += find_way(x, y + 1);
        return res;
    }
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    printf("%d\n", find_way(1, 1));
    return 0;
}