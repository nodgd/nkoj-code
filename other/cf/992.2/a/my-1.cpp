#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

int N, x, ans;
bool f[200000 + 5];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &x);
        if (x) {
            x += 100000;
            ans += !f[x];
            f[x] = 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}