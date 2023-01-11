#include <bits/stdc++.h>

using namespace std;

int main() {
    int T, N, M;
    scanf("%d", &T);
    for (int i = 1; i <= T; i ++) {
        scanf("%d%d", &N, &M);
        printf("%d\n", N - (N - 1) / M & 1);
    }
    return 0;
}