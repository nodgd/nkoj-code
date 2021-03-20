#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N, K, ans, s[MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    s[1] = 1;
    for (int i = 2; i <= N; i ++) {
        for (int j = i; j >= 1; j --) {
            s[j] = (s[j - 1] + (i - 1ll) * s[j]) % P;
        }
    }
    for (int i = 0; i <= K; i ++) {
        printf("%d%c", s[N - i], i < K ? ' ' : '\n');
        ans += s[N - i], ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}