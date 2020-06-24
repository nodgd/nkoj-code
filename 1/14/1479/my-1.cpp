#include <bits/stdc++.h>

using namespace std;

int T, N;
string s[15], ans;

int main() {
    cin >> T;
    while (T --) {
        cin >> N;
        for (int i = 0; i < N; i ++) {
            cin >> s[i];
        }
        ans = "";
        for (int len = s[0].length(); len >= 3; len --) {
            for (int i = 0; i + len <= s[0].length(); i ++) {
                string t = s[0].substr(i, len);
                bool ok = true;
                for (int j = 1; j < N; j ++) {
                    if (s[j].find(t) == -1) {
                        ok = false;
                    }
                }
                if (ok && (ans.length() < t.length() || ans.length() == t.length() && ans > t)) {
                    ans = t;
                }
            }
        }
        if (ans == "") {
            cout << "no significant commonalities" << endl;
        } else {
            cout << ans << endl;
        }
    }
    return 0;
}