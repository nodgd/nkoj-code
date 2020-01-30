#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

char s[MAX_N], t[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data11.in", "w", stdout);
    int T = 1;
    int N = 200000;
    printf("%d\n", T);
    while (T --) {
        int a = 100000;
        for (int i = 1; i <= a; i ++) {
            s[i] = 'a' + (i == a);
        }
        s[a + 1] = 0;
        int b = 100000;
        for (int i = 1; i <= b; i ++) {
            t[i] = 'b' - (i == b);
        }
        t[b + 1] = 0;
        printf("%s\n%s\n", s + 1, t + 1);
    }
    return 0;
}