#include <bits/stdc++.h>

using namespace std;

const int P = 1000000007;

long long solve(int s) {
    long long res = 5;
    for (int i = 2; i <= s; i ++) {
        res = res * 25 % P;
    }
    return res;
}

int main() {
    int s[3];
    long long ans;
    cin >> s[0] >> s[1] >> s[2];
    sort(s, s + 3);
    if (s[0] == s[2]) {
        long long t = solve(s[0]);
        ans = t * (t - 1) % P * (t - 2) % P;
    } else if (s[0] == s[1]) {
        long long t = solve(s[1]);
        ans = t * (t - 1) % P;
        ans = ans * solve(s[2]) % P;
    } else if (s[1] == s[2]) {
        long long t = solve(s[1]);
        ans = t * (t - 1) % P;
        ans = ans * solve(s[0]) % P;
    } else {
        ans = solve(s[0]) * solve(s[1]) % P * solve(s[2]) % P;
    }
    printf("%lld\n", ans);
    return 0;
}