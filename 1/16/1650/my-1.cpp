#include <bits/stdc++.h>

using namespace std;

int main() {
    int a, b, x, y, t;
    scanf("%d%d", &a, &b);
    for (x = a, y = b; y; t = y, y = x % y, x = t);
    printf("%d\n", a * b / x);
    return 0;
}