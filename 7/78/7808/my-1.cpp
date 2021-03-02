#include <bits/stdc++.h>

using namespace std;

int main() {
    ios::sync_with_stdio(0);
    string s;
    int ans = 0;
    cin >> s;
    for (int i = 1; i < s.length(); i ++) {
        ans += s[i] != s[i - 1];
    }
    cout << ans << endl;;
    return 0;
}