#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int n, m;
char a[MAX_N], b[MAX_N];

int main() {
    scanf("%s", a + 1);
    n = strlen(a + 1);
    for (int i = 1; i <= n; i ++) {
        if (a[i] == b[m]) {
            m --;
        } else {
            b[++ m] = a[i];
        }
    }
    b[m + 1] = 0;
    printf("%s\n", b + 1);
    return 0;
}