#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int T, N;
long long ans, A, B;
char s[MAX_N];

int main() {
    scanf("%d", &T);
    for (; T --; ) {
        scanf("%d%d%d", &N, &A, &B);
        B = A - B;
        scanf("%s", s + 1);
        int p = 0, q;
        for (int i = 1; i <= N; i ++) p += s[i] == '0';
        ans = 0;
        // printf("s=%s, p=%d, q=%d\n", s + 1, p, q);
        for (q = p + 1; p >= 1; p --, q ++) {
            for (; p >= 1 && s[p] == '0'; p --);
            for (; q <= N && s[q] == '1'; q ++);
            if (p >= 1) ans += min(A, 1ll * B * (q - p));
        }
        printf("%lld\n", ans);
    }
    return 0;
}