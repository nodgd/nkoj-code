#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 Rand(time(0));

    int N = 200000;
    int Q = 200000;
    static char s[200000 + 5];
    for (int i = 1; i <= N; i ++) {
        s[i] = s[i - 1];
        if (i == 1 || (i < N * 0.1 || i > N * 0.9) && Rand() % 100 == 0) {
            s[i] = Rand() % 26 + 'a';
        }
    }

    FILE *f = fopen("1.in", "w");
    fprintf(f, "%s\n", s + 1);
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        fprintf(f, "%d %d\n", l, r);
    }
    return 0;
}