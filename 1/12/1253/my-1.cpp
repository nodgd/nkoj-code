#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N;
int f[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = i << 1; j <= N; j += i) {
            f[j] += i;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i; j ++) {
            f[i] = max(f[i], f[i - j] + f[j]);
        }
    }
    printf("%d\n", f[N]);
    return 0;
}