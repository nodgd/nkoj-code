#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

long long ans;
int N, r[MAX_N];
char a[MAX_N];

int main() {
    scanf("%d%s", &N, a + 1);
    a[0] = '#', a[N + 1] = '$';
    for (int i = 1, o = 1; i <= N; i ++) {
        int k = max(0, min(r[o + o - i], o + r[o] - i));
        for (; (a[i + k] ^ a[i - 1 - k]) == 1; k ++);
        ans += r[i] = k;
        o = o + r[o] < i + r[i] ? i : o;
    }
    printf("%lld\n", ans);
    return 0;
}