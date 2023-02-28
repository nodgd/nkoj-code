#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(23333);

const int MAX_N = 1000000 + 5;
char s[MAX_N];

int main() {
    int N = 1000000;
    int K = 1;
    for (int i = 1; i <= N; i ++) {
        s[i] = Rand() % 2 ? 'W' : 'B';
    }
    for (int i = 1; i <= N; i ++) {
        if (Rand() % 10) {
            s[i] = 'X';
        }
    }
    printf("%d %d\n", N, K);
    printf("%s\n", s + 1);
    return 0;
}