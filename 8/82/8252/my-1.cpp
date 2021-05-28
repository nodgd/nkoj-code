#include <bits/stdc++.h>

using namespace std;

int T, N, a[25];

int main() {
    scanf("%d", &T);
    for (; T --; ) {
        scanf("%d", &N);
        a[2] = 0;
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        printf("%d\n", a[1] - a[2]);
    }
    return 0;
}