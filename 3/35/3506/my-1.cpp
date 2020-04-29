#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30 + 5;

int N;
long long f[MAX_N][2];

int main() {
    scanf("%d", &N);
    f[1][0] = f[1][1] = 1;
    for (int i = 2; i <= N + 1; i ++) {
        f[i][0] = f[i - 1][1] * 2;
        f[i][1] = f[i][0] + f[i - 1][0];
    }
    printf("%lld\n", f[N + 1][1]);
    return 0;
}