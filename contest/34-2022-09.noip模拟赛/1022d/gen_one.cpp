#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
mt19937 Rand(time(0));

int N;
char s[MAX_N];

int main() {
    N = 100000;
    for (int i = 0, x; i + 3 <= N; ) {
        do {
            x = Rand() % (N - i) + 1;
        } while ((~x & 1) || x < 3);
        fprintf(stderr, "%d,", x);
        for (; x; x --) {
            s[++ i] = 'a' + (~x & 1);
        }
    }
    printf("%s\n", s + 1);
    return 0;
}