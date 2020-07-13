#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, x, s = 0;
    scanf("%d", &n);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &x);
        s += x;
    }
    if (s %= n) {
        printf("Poor WJJ!\n");
    } else {
        printf("Lucky WJJ!\n");
    }
    return 0;
}