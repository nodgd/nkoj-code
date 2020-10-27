#include <bits/stdc++.h>

using namespace std;

const int MAX_LEN = 10000 + 5;

char a[MAX_LEN], b[MAX_LEN];

int main() {
    for (int i = 1; i <= 10; i ++) {
        scanf("%s%s", a, b);
        int n = (a[strlen(a) - 1] - '0') % 5;
        int m = (b[strlen(b) - 1] - '0') % 5;
        if ((n == 2 || n == 3) && (m == 2 || m == 3)) {
            printf("Shadow\n");
        } else {
            printf("Matrix67\n");
        }
    }
    return 0;
}