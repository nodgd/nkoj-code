#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int T, N;
char s[MAX_N];

int main() {
    scanf("%d", &T);
    for (; T --; ) {
        scanf("%d%s", &N, s + 1);
        int a = 0, b = 0, c = 0;
        for (int i = 1; i <= N; i ++) {
            if (s[i] == 'U') c += b;
            if (s[i] == 'Q') b += a;
            if (s[i] == 'C') a += 1;
        }
        printf("%d\n", c);
    }
    return 0;
}