#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, len;
    cin >> N;
    for (len = 1; ; len ++) {
        if (N > 1 << len) {
            N -= 1 << len;
        } else {
            break;
        }
    }
    N --;
    for (int i = len - 1; i >= 0; i --) {
        printf(N >> i & 1 ? "7" : "4");
    }
    printf("\n");
    return 0;
}