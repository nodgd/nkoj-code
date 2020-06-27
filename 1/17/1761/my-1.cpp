#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int A, B, cnt[2], f[MAX_N];
char a[MAX_N], b[MAX_N];

int main() {
    scanf("%s%s", a + 1, b + 1);
    A = strlen(a + 1);
    B = strlen(b + 1);
    f[1] = 0;
    for (int i = 2, j = 0; i <= B; i ++) {
        for (; j && b[i] != b[j + 1]; j = f[j]);
        j += b[i] == b[j + 1];
        f[i] = j;
    }
    for (int i = 1; i <= A; i ++) {
        cnt[a[i] - '0'] ++;
    }
    for (int i = 1, j = 0; i <= A; i ++) {
        if (cnt[b[j + 1] - '0']) {
            a[i] = b[j + 1];
            cnt[b[j + 1] - '0'] --;
            if (++ j == B) {
                j = f[j];
            }
        } else {
            a[i] = b[j + 1] ^ 1;
            cnt[a[i] - '0'] --;
        }
    }
    printf("%s\n", a + 1);
    return 0;
}