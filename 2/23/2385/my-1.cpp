#include <bits/stdc++.h>

using namespace std;

char a[1005];
int ans, len, b[1005];

int main() {
    scanf("%s", a);
    len = strlen(a);
    for (int i = 0; i < len; i ++) {
        b[len - i] = a[i] - '0';
    }
    for (ans = 1; len >= 1 && (~b[1] & 1); ans ++) {
        for (int i = len; i >= 1; i --) {
            b[i - 1] += (b[i] & 1) * 10, b[i] >>= 1;
        }
        for (; len >= 1 && b[len] == 0; len --);
    }
    printf("%d\n", ans);
    return 0;
}