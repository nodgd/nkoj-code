#include <bits/stdc++.h>

using namespace std;

int N;
char a[1 << 8 | 5];

bool check() {
    if (a[0] == '0') return 0;
    for (int s = 1; s < 1 << N; s ++) {
        if (a[s] == '1') {
            for (int t = s - 1 & s; t != s; t = t - 1 & s) {
                if (a[t] == '0') return 0;
            }
        }
    }
    return 1;
}

int main() {
    scanf("%d%s", &N, a);
    if (check()) {
        printf("Possible\n");
    } else {
        printf("Impossible\n");
    }
    return 0;
}