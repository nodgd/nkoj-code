#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, k;
    scanf("%d%d", &n, &k);
    if (n %= k + 1) {
        printf("%d\n", n);
    } else {
        printf("lose\n");
    }
    return 0;
}