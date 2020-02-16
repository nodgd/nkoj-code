#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, N = 1;
    scanf("%d", &n);
    for (int i = 2; i <= n; i ++) {
        N += i + (i & 1);
    }
    printf("%d\n", N);
    return 0;
}