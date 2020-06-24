#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_LEN = 10 + 5;
const int MAX_PSG = 200000 + 5;
const int BASE = 29;

int N, M;
set<i64> hs[MAX_LEN];
char b[MAX_PSG];
char f[MAX_PSG];

bool read_and_hash() {
    static char s[MAX_LEN];
    scanf("%s", s + 1);
    int len = strlen(s + 1);
    if (len == 1 && s[1] == '.') {
        return false;
    }
    i64 x = 0;
    for (int i = len; i >= 1; i --) {
        x = x * BASE + (s[i] - 'A' + 1);
    }
    hs[len].insert(x);
    return true;
}

int main() {
    while (read_and_hash());
    while (scanf("%s", b + 1 + M) != -1) {
        M += strlen(b + 1 + M);
    }
    f[0] = 1;
    for (int i = 1; i <= M; i ++) {
        i64 x = 0;
        for (int j = 1; j <= 10; j ++) {
            x = x * BASE + (b[i + 1 - j] - 'A' + 1);
            if (f[i - j] && hs[j].count(x)) {
                f[i] = 1;
                break;
            }
        }
    }
    for (; !f[M]; M --);
    printf("%d\n", M);
    return 0;
}