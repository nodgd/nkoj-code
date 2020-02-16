#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

char s[MAX_N];

int main() {
    scanf("%s", s + 1);
    int N = strlen(s + 1);
    int ans = 1;
    if (s[1] != 'z' || s[N] != 'b') {
        ans = N + 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (s[i - 1] == 'z') {
            if (s[i] != 'w') {
                ans = N + 1;
            }
        } else if (s[i - 1] == 'w') {
            if (s[i] == 'w') {
                ans = N + 1;
            }
        } else {
            if (s[i] == 'b') {
                ans = N + 1;
            } else if (s[i] == 'z') {
                ans ++;
            }
        }
    }
    if (ans < N) {
        printf("Yes\n%d\n", ans);
    } else {
        printf("No\n");
    }
    return 0;
}