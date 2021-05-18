#include <bits/stdc++.h>

using namespace std;

int N, M;
string b, c;

int main() {
    scanf("%d%d", &N, &M);
    set<int> s;
    s.insert(1);
    for (int i = 1; i <= N; i ++) {
        int a = *s.begin();
        s.erase(a);
        s.insert(a * 2 + 1);
        s.insert(a * 4 + 5);
        b += to_string(a);
    }
    for (int i = 0; i < b.length(); i ++) {
        for (; c.size() && M && c.back() < b[i]; c.pop_back(), M --);
        c.push_back(b[i]);
    }
    c.resize(c.size() - M);
    cout << b << endl << c << endl;
    return 0;
}