#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

mt19937 Rand(6748);
char s[MAX_N];

int main() {
    int N = 32768;
    s[0] = 0;
    for (int i = 1, j = 1; i < N; i ++) {
        if (j << 1 <= i) j <<= 1;
        s[i] = s[i - j] ^ 1;
    }
    for (int i = N - 1; i >= 0; i --) {
        if (s[i] == 0) {
            s[i * 2] = 'a';
            s[i * 2 + 1] = 'b';
        } else {
            s[i * 2] = 'a';
            s[i * 2 + 1] = 'c';
        }
    }
    N *= 2;
    for (int i = N / 2; i < N; i ++) {
        s[i] = s[N - 1 - i];
        if (s[i] != 'a') s[i] ^= 1;
    }
    // if (1) {
    //     int l, r;
    //     do {
    //         l = Rand() % (N / 2);
    //         // r = Rand() % (N / 2) + (N / 2);
    //         r = l + N / 2;
    //     } while (s[l] == s[r]);
    //     swap(s[l], s[r]);
    //     fprintf(stderr, "l=%d, r=%d\n", l, r);
    // }
    printf("%s\n", s);
    return 0;
}