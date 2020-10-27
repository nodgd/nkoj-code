#include <bits/stdc++.h>

using namespace std;

char s[5000000 + 5];

void create(int n) {
    if (n <= 10) {
        for (int i = 1; i <= n; i ++) {
            do {
                s[i] = 'a' + rand() % 26;
            } while (s[i] == s[i - 1]);
        }
    } else {
        int m = n / 2 - (rand() << 15 | rand()) % (n / 4);
        create(m);
        for (int i = 1; i <= m; i ++) {
            s[n - m + i] = s[i];
        }
        for (int i = m + 1; i <= n - m; i ++) {
            s[i] = s[i - m];
        }
    }
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data5.in", "w", stdout);
    int N = 5000000;
    for (int k = 1; k <= 2; k ++) {
        int n = 1500000;
        N -= n;
        create(n);

        // bool ok = false;
        // for (int i = 1; i <= n; i ++) {
        //     ok |= s[i] == s[i % n + 1];
        // }
        // if (!ok) {
        //     int i = (rand() << 15 | rand()) % n + 1;
        //     s[i % n + 1] = s[i];
        // }

        s[n + 1] = 0;
        assert(strlen(s + 1) == n);
        printf("%s\n", s + 1);
    }
    for (int k = 3; N; k ++) {
        int n = N >= 50 ? rand() % 50 + 1 : N;
        N -= n;
        create(n);

        // bool ok = false;
        // for (int i = 1; i <= n; i ++) {
        //     ok |= s[i] == s[i % n + 1];
        // }
        // if (!ok) {
        //     int i = (rand() << 15 | rand()) % n + 1;
        //     s[i % n + 1] = s[i];
        // }

        s[n + 1] = 0;
        assert(strlen(s + 1) == n);
        printf("%s\n", s + 1);
    }
    return 0;
}