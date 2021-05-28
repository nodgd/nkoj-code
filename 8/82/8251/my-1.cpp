#include <bits/stdc++.h>

using namespace std;

int N, a[45];
string str;
int ans, b[32];

int main() {
    ios::sync_with_stdio(false);
    cin >> N;
    for (int i = 1; i <= N; i ++) {
        cin >> str;
        for (char c: str) {
            a[i] ^= 1 << c - 'a';
        }
    }
    for (int i = 1; i <= N; i ++) {
        int t = a[i];
        for (int j = 25; j >= 0; j --) {
            if (t >> j & 1) {
                if (b[j]) t ^= b[j];
                else { b[j] = t; break; }
            }
        }
        ans += t == 0;
    }
    printf("%lld\n", 1ll << ans);
    return 0;
}