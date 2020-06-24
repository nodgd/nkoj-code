#include <bits/stdc++.h>

using namespace std;

int N;
string s[35], t;

void check() {
    for (int i = 1; i <= N; i ++) {
        if (s[i].find(t) != -1) {
            return;
        }
    }
    cout << t << endl;
    exit(0);
}
void dfs(int i, int len) {
    if (i == len) {
        check();
        return;
    }
    for (char c = 'a'; c <= 'z'; c ++) {
        t[i] = c;
        dfs(i + 1, len);
    }
}

int main() {
    cin >> N;
    for (int i = 1; i <= N; i ++) {
        cin >> s[i];
    }
    for (int l = 1; ; l ++) {
        t.resize(l, '_');
        dfs(0, l);
    }
    return 0;
}