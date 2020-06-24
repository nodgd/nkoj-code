#include <bits/stdc++.h>

using namespace std;

void dfs_sort(string &a) {
    vector<string> vs;
    for (int l = 0, r, x; l < a.length(); l = r) {
        for (r = l + 1, x = 1; r < a.length() && x; x += a[r] == '0' ? 1 : -1, r ++);
        string s = a.substr(l + 1, r - l - 2);
        dfs_sort(s);
        vs.push_back("0" + s + "1");
    }
    sort(vs.begin(), vs.end());
    a = "";
    for (string &s: vs) {
        a += s;
    }
}

int main() {
    ios::sync_with_stdio(false);
    int T;
    cin >> T;
    while (T --) {
        string a, b;
        cin >> a >> b;
        if (a.length() != b.length()) {
            printf("different\n");
        } else {
            dfs_sort(a);
            dfs_sort(b);
            printf(a == b ? "same\n" : "different\n");
        }
    }
    return 0;
}