#include <bits/stdc++.h>

using namespace std;

map<string, int> s[2];
queue<string> q[2];

string st0, st1;
int m;

string LtoR(string s, int L, int R) {
    string t = s;
    char tmp = t[L];
    for (int i = L; i < R; i ++) {
        t[i] = t[i + 1];
    }
    t[R] = tmp;
    return t;
}
string RtoL(string s, int L, int R) {
    string t = s;
    char tmp = t[R];
    for (int i = R; i > L; i --) {
        t[i] = t[i - 1];
    }
    t[L] = tmp;
    return t;
}
bool check(string st, int p, int step) {
    if (s[p].find(st) != s[p].end()) {
        return false;
    }
    ++ step;
    if (s[p ^ 1].find(st) == s[p ^ 1].end()) {
        s[p][st] = step;
        q[p].push(st);
        return false;
    }
    cout << s[p ^ 1][st] + step << endl;
    return true;
}

int main() {
    cin >> st0 >> st1;
    int len = st0.length();
    if (len != st1.length()) {
        cout << -1 << endl;
        return 0;
    }
    if (st0 == st1) {
        cout << 0 << endl;
        return 0;
    }
    cin >> m;
    s[0][st0] = 0; q[0].push(st0); 
    s[1][st1] = 0; q[1].push(st1);
    for (int p = 0; !(q[0].empty() && q[1].empty()); p ^= 1) {
        string st = q[p].front(); q[p].pop();
        int step = s[p][st];
        if ((p == 0 && (
                check(LtoR(st, m, len - 1), p, step) || 
                check(RtoL(st, 0, m), p, step)
            )) ||
            (p == 1 && (
                check(LtoR(st, 0, m), p, step) || 
                check(RtoL(st, m, len - 1), p, step)
            ))) {
            return 0;
        }
    }
    cout << -1 << endl;
    return 0;
}