#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, M;
char a[MAX_N][MAX_N], b[35];
int ans[MAX_N];

int check(const char s[], const char t[]) {
    for (int i = 0, j = 0; t[i]; i ++, j ++) {
        for (; s[j] && s[j] != t[i]; j ++);
        if (!s[j]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i]);
        for (int j = 0; a[i][j]; j ++) {
            if (a[i][j] >= 'a') {
                a[i][j] -= 32;
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%s", b);
        for (int j = 0; b[j]; j ++) {
            if (b[j] >= 'a') {
                b[j] -= 32;
            }
        }
        for (int j = 1; j <= N; j ++) {
            ans[j] += check(a[j], b);
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}