#include <bits/stdc++.h>


int main() {
    using namespace std;
    const int MAX_N = 1000 + 5;
    static int N, f[MAX_N], i, d = 1;
    scanf("%d", &N);
    for (i = N; i >= 3; ) {
        for (int j = d == 1 ? 1 : N, k = 0; j != (d == 1 ? N + 1 : 0); j += d) {
            if (!f[j]) {
                if (++ k == 3) {
                    i --;
                    f[j] = 1;
                    k = 0;
                }
            }
        }
        d = -d;
    }
    for (int j = d == 1 ? 1 : N; j != (d == 1 ? N + 1 : 0); j += d) {
        if (!f[j]) {
            printf("%d\n", j);
            break;
        }
    }
    return 0;
}