#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;
const int MAX_N = 1000000 + 5;
const i64 P = 47000000000000009ll, B = 29;

int N;
char s[MAX_N];
i64 pw[MAX_N], ha[MAX_N];

inline i64 get_hash(int l, int r) {
    return (ha[r] - P - (i128)ha[l - 1] * pw[r - l + 1]) % P;
}

int main() {
    scanf("%d%s", &N, s + 1);
    for (int i = pw[0] = 1; i <= N; i ++) {
        pw[i] = pw[i - 1] * B % P;
        ha[i] = (ha[i - 1] * B + (s[i] - 'a' + 1)) % P;
    }
    int ans = 0, f = 0;
    for (int i = N >> 1; i >= 1; i --) {
        for (f = min((N >> 1) - i, f + 2); f; f --) {
            if (get_hash(i + 1, i + f) == get_hash(N - i - f + 1, N - i)) {
                break;
            }
        }
        if (get_hash(1, i) == get_hash(N - i + 1, N)) {
            ans = max(ans, i + f);
        }
    }
    printf("%d\n", ans);
    return 0;
}