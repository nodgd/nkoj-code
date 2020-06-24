#include <bits/stdc++.h>

using namespace std;

int N;
string s, t;

int main() {
    cin >> N;
    while (s.length() < N) {
        cin >> t;
        s += t;
    }
    s += s;
    int i = 0, j = 1, k;
    while (i < N && j < N) {
        for (k = 0; k < N && s[i + k] == s[j + k]; k ++);
        if (k == N) {
            break;
        }
        (s[i + k] < s[j + k] ? j : i) += k + 1;
        j += i == j;
    }
    printf("%d\n", min(i, j));
    return 0;
}