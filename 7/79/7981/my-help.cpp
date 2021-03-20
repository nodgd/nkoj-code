#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N, K, ans, s[MAX_N];

int main() {
    freopen("my-help.out", "w", stdout);
    N = 1000;
    s[0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = i; j >= 1; j --) {
            s[j] = (s[j - 1] + (i - 1ll) * s[j]) % P;
        }
        s[0] = 0;
        printf("n=%d: ", i);
        for (int j = i; j >= 1; j --) {
            printf("%d%c", s[j], j > 1 ? ' ' : '\n');
        }
    }
    return 0;
}