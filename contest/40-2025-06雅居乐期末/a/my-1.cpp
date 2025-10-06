#include <bits/stdc++.h>

using namespace std;

int n, k;
string s;

int main() {
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> s >> k;
        for (int j = 0; j < s.size(); j ++) {
            if (s[j] >= 'a') {
                s[j] -= 32;
            } else {
                s[j] += 32;
            }
        }
        cout << s << endl;
    }
    return 0;
}