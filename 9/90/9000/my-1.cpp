#include <bits/stdc++.h>

using namespace std;

int main() {
    int a, b;
    scanf("%d%d", &a, &b);
    a = a + b & 1023;
    if (a >= 512) a -= 1024;
    printf("%d\n", a);
    return 0;
}