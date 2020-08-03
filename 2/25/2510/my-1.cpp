#include <bits/stdc++.h>

using namespace std;

int n;
string name;
map<string, int> cnt;

int main() {
    ios::sync_with_stdio(false);
    cin >> n;
    while (n --) {
        cin >> name;
        cnt[name] = cnt.count(name) ? cnt[name] + 1 : 1;
    }
    for (auto &p: cnt) {
        cout << p.first << " " << p.second << endl;
    }
    return 0;
}