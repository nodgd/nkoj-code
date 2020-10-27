#include <bits/stdc++.h>

using namespace std;

int n, c[10 + 5][2], N;
string a, b[1 << 10 | 5];

int main() {
    cin >> a;
    stack<int> st;
    for (int i = 0; i < (int) a.length(); i ++) {
        if (a[i] == '(') {
            st.push(i);
        } else if (a[i] == ')') {
            c[n][0] = st.top();
            c[n][1] = i;
            n ++;
            st.pop();
        }
    }
    for (int s = 1; s < 1 << n; s ++) {
        string t = a;
        for (int i = 0; i < n; i ++) {
            if (s >> i & 1) {
                t[c[i][0]] = t[c[i][1]] = '_';
            }
        }
        for (int i; ~(i = t.find("_"));) {
            t = t.substr(0, i) + t.substr(i + 1);
        }
        b[N ++] = t;
    }
    sort(b, b + N);
    N = unique(b, b + N) - b;
    for (int i = 0; i < N; i ++) {
        cout << b[i] << endl;
    }
    return 0;
}