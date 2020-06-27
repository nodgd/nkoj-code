#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 10 | 5;

int n, N;
char a[MAX_N], b[MAX_N];

int main() {
    scanf("%d", &n);
    N = 1 << n;
    a[1] = 1, b[1] = '#';
    for (int i = 1; i <= N; i ++) {
        for (int j = 2; j <= N + 1 - i; j ++) {
            a[j] ^= a[j - 1];
            b[j] = a[j] ? '#' : '_';
        }
        printf("%s\n", b + 1);
        b[N + 1 - i] = '.';
    }
    return 0;
}