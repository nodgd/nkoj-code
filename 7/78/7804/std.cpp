#include <bits/stdc++.h>

using namespace std;

int N, f[1 << 20];

int main() {
    scanf("%d", &N);
    f[0] = 1;
    for (int i = 2; i < N; i ++) {
        if (N % i) continue;
        for (register int j = i; j < N; j ++) {
            f[j] += f[j - i];
        }
    }
    printf("%d\n", f[N - 1] & 0x7fffffff);
    return 0;
}