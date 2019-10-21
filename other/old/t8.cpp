#include <iostream>
#include <string>
#include <assert.h>

using namespace std;

const int MAX_L = 202;

string s, t;
int pre[MAX_L], suf[MAX_L];

int main() {
    cin >> s >> t;
    int slen = s.length();
    int tlen = t.length();
    for (int i = 0, j = 0; i < slen; ++ i) {
        if (j < tlen && s[i] == t[j]) ++ j;
        pre[i] = j;
    }
    for (int i = slen - 1, j = tlen - 1; i >= 0; -- i) {
        if (j >= 0 && s[i] == t[j]) -- j;
        suf[i] = j;
    }
    suf[slen] = tlen - 1;
    int ans = 0;
    for (int i = 0, j = 0, tmp = 0; i <= slen; i ++) {
        while (j <= tlen && tmp >= suf[j] + 1) ++ j;
        assert(j - i - 1 >= 0);
        ans = max(ans, j - i - 1);
        tmp = pre[i];
    }
    cout << ans << endl;
    return 0;
}