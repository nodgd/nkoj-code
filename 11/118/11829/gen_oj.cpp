#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <ctime>

using namespace std;

const int MAX_N = 100000 + 5;
char s[MAX_N], t[MAX_N];

int main() {
    srand(time(0));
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
    int M = 100000 - N >> 1;
    for (int i = 0; i < M; i ++) {
        t[i] = rand() % 3 + 'a';
    }
    printf("%s", t);
    printf("%s", s);
    reverse(t, t + M);
    printf("%s\n", t);
    return 0;
}