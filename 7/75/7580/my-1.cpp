#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

long long N, ans;
char s[MAX_N];

int main() {
    scanf("%s", s + 1);
    N = strlen(s + 1);
    for (int i = 1, c = 0; i <= N; i ++) {
        if (s[i] == 'A') {
            c ++;
        } else if (s[i] == 'B' && s[i + 1] == 'C') {
            ans += c, i ++;
        } else {
            c = 0;
        }
    }
    printf("%lld\n", ans);
    return 0;
}