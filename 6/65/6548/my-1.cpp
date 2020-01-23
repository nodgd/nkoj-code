#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, a, ans = 0;
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a);
        for (; ~a & 1; a >>= 1) {
            ans ++;
        }
    }
    printf("%d\n", ans);
    return 0;
}