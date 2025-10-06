#include <bits/stdc++.h>

using namespace std;

int main() {
    int A, B, d, ans = 1;
    scanf("%d%d", &A, &B);
    for (int d = 1; d <= B; d ++) {
        if (B / d >= (A - 1) / d + 2) {
            ans = d;
        }
    }
    printf("%d\n", ans);
    return 0;
}