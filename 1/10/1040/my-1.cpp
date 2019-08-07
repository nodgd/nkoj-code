#include <iostream>
#include <string>
#include <algorithm>

const int MAX_N = 2000 + 5;

int N;
std::string str[MAX_N];
int f[MAX_N];

int main() {
    std::cin >> N;
    for (int i = 1; i <= N; i ++) {
        std::cin >> str[i];
    }
    for (int i = 1; i <= N; i ++) {
        f[i] = 1;
        for (int j = str[i].length() - 1; j >= 1; j --) {
            std::string tmp = str[i].substr(0, j);
            std::string * sp = lower_bound(str + 1, str + 1 + N, tmp);
            if ((* sp).length() == j) {
                f[i] = f[sp - str] + 1;
                break;
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        if (ans < f[i]) {
            ans = f[i];
        }
    }
    printf("%d\n", ans);
    return 0;
}