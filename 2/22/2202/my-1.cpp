#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, f[MAX_N];
char a[MAX_N];

int main() {
    while (scanf("%s", a + 1) && a[1] != '.') {
        N = strlen(a + 1);
        f[1] = 0;
        for (int i = 2, j = 0; i <= N; i ++) {
            for (; j && a[i] != a[j + 1]; j = f[j]);
            j += a[i] == a[j + 1];
            f[i] = j;
        }
        printf("%d\n", N % (N - f[N]) ? 1 : N / (N - f[N]));
    }
    return 0;
}