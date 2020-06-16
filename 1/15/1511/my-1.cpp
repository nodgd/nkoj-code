#include <bits/stdc++.h>

using namespace std;

//n = 1: 6;
//n = 2: 94;
//n > 2: 999 是奇数 = 2 * k + 1 = (k + 1) ^ 2 - k ^ 2
//       998 % 8 = 6 但(a ^ 2 + b ^ 2) % 8 != 6

int main() {
    int n;
    scanf("%d", &n);
    n = n == 1 ? 6 : n == 2 ? 13 : n * 9 - 1;
    printf("%d\n", n);
    return 0;
}