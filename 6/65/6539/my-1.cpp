#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, a, ans_a = 1999999999, ans_i;
    scanf("%d", &n);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &a);
        a = (a - i + n) / n;
        if (ans_a > a) {
            ans_a = a;
            ans_i = i;
        }
    }
    printf("%d\n", ans_i);
    return 0;
}