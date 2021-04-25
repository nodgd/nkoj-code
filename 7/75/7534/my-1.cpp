#include <bits/stdc++.h>

using namespace std;

int main() {
    int T, N, A, a;
    scanf("%d", &T);
    for (int i = 1; i <= T; i ++) {
        scanf("%d", &N);
        A = 0;
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a);
            A = max(A, a);
        }
        printf(A > 2 || A == 2 && N >= 2 || N >= 3 ? "yes\n" : "no\n");
    }
    return 0;
}