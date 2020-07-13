#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, m, x;
    scanf("%d%d", &n, &x);
    m = n + 1 >> 1;
    for (int i = 1; i <= n; i ++) {
        printf("%d", x);
    }
    printf("\n");
    for (int i = 2; i < m; i ++) {
        printf("%d", x);
        for (int j = 2; j < n; j ++) {
            printf(" ");
        }
        printf("%d\n", x);
    }
    for (int i = 1; i <= n; i ++) {
        printf("%d", x);
    }
    printf("\n");
    return 0;
}