#include <bits/stdc++.h>

using namespace std;

int main() {
    int A, B, C, D, a, b, c, d, ans;
    scanf("%d%d%d%d", &A, &B, &C, &D);
    a = min(A, B);
    b = min(B, C);
    c = min(C, D);
    d = min(D, A);
    ans = min(a + c, b + d);
    printf("%.1lf\n", 0.5 * ans);
    return 0;
}