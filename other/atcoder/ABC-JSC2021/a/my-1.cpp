#include <bits/stdc++.h>

using namespace std;

int main() {
    int x, y, z, w;
    scanf("%d%d%d", &x, &y, &z);
    w = y * z / x;
    w -= y * z == w * x;
    printf("%d\n", w);
    return 0;
}