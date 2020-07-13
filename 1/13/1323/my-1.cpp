#include <bits/stdc++.h>

using namespace std;

int N, M, a[40005];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        for (int j = i; j <= N; j += i) {
            a[j] = (a[j] + i) & 3;
        }
    }
    for (int i = 1; i <= N; i ++) {
        a[i] &= 3;
        a[i] += a[i] == 0 ? 4 : 0;
        printf("%d\n", a[i]);
    }
    return 0;
}