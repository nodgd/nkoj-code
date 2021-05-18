#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, A, B;
string S, T, R;

void update(string &s, int p) {
    int x = s[p] - '0', y = x;
    for (int i = 1; i <= 10; i ++) {
        x = (x + A) % 10;
        y = min(y, x);
    }
    x = s[p] - '0';
    for (int i = p; i < N; i += 2) {
        s[i] = s[i] - x + y;
        if (s[i] < '0') s[i] += 10;
        if (s[i] > '9') s[i] -= 10;
    }
}
int main() {
    ios::sync_with_stdio(0);
    cin >> S >> A >> B;
    N = S.length();
    R = S;
    for (int x = 0; ; ) {
        T = S.substr(x) + S.substr(0, x);
        if (B & 1) update(T, 0);
        update(T, 1);
        if (R > T) R = T;
        x = (x + B) % N;
        if (x == 0) break;
    }
    cout << R << endl;
    return 0;
}