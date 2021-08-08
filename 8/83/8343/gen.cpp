#include <bits/stdc++.h>

using namespace std;

const int MAX_L = 1000 + 5;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);

    int N = 10;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int L = 500;
        if (i & 1) L -= rand() % (L / 20);
        string a;
        for (int i = 1; i <= L; i ++) {
            if (i > 1 && rand() % 10) a += a.back();
            else a += 'a' + rand() % 26;
        }
        printf("%s\n", a.c_str());
    }
    int L = 1000;
    string b;
    for (int i = 1; i <= L; i ++) {
        if (i > 1 && rand() % 10) b += b.back();
        else b += 'a' + rand() % 26;
    }
    printf("%s\n", b.c_str());

    int Q = 1000000;
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int s = 1 << N;
        s = rand() % (s - 1) + 1;
        int x = (rand() << 15 | rand()) % L + 1;
        int y = (rand() << 15 | rand()) % L + 1;
        if (x > y) swap(x, y);
        printf("%d %d %d\n", s, x, y);
    }
    return 0;
}