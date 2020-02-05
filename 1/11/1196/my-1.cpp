#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_B = 100000 + 5;

int pos[MAX_B];

int main() {
    int a, b;
    string ans;
    scanf("%d%d", &a, &b);
    if (a >= b) {
        ans = to_string(a / b) + ".";
        a %= b;
    } else {
        ans = "0.";
    }
    while (a && !pos[a]) {
        pos[a] = ans.length();
        ans += '0' + a * 10 / b;
        a = a * 10 % b;
    }
    if (a) {
        ans = ans.substr(0, pos[a]) + "(" + ans.substr(pos[a]) + ")";
    }
    if (ans.back() == '.') {
        ans += '0';
    }
    for (int i = 0; i < ans.length(); i ++) {
        printf("%c", ans[i]);
        if (i % 76 == 75 || i == ans.length() - 1) {
            printf("\n");
        }
    }
    return 0;
}