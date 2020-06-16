#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, k;
    scanf("%d", &n);
    while (n --) {
        scanf("%d", &k);
        printf("%d\n", __builtin_popcount(k));
    }
    return 0;
}