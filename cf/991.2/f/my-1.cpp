#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

string dfs(i64 n, i64 am, int len) {
    string ans = to_string(n);
    if (n <= 1000 || len < 3) {
        return ans;
    }
    if (len > ans.length()) {
        len = ans.length();
    }
    for (i64 b = 33; b >= 2; b --) {
        // i64 a = min(am, (i64)pow(n, 1.0 / b));
        i64 a = (i64)pow(n, 1.0 / b);
        a += pow(a + 1, b) - 0.5 <= n;
        for (; a >= 2; a --) {
            i64 ab = pow(a, b);
            i64 c = n / ab;
            string tmp = (c > 1 ? dfs(c, am, 20) + "*" : "") + to_string(a) + "^" + to_string(b);
            // printf("n=%lld, ans=%s, tmp=%s, ab=%lld\n", n, ans.c_str(), tmp.c_str(), ab);
            if (tmp.length() > len) {
                break;
            }
            c = n - c * ab;
            if (c) {
                tmp += "+" + dfs(c, a, len - 1 - tmp.length());
            }
            // printf("n=%lld, ans=%s, tmp=%s, ab=%lld\n", n, ans.c_str(), tmp.c_str(), ab);
            if (ans.length() > tmp.length()) {
                ans = tmp;
                len = ans.length();
            }
        }
    }
    return ans;
}

int main() {
    i64 n;
    scanf("%lld", &n);
    string ans = dfs(n, n, 20);
    printf("%s\n", ans.c_str());
    return 0;
}
