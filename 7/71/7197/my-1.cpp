#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, a, ans = 0;
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a);
        ans ^= a << 1;
    }
    printf("%d\n", ans);
    return 0;
}