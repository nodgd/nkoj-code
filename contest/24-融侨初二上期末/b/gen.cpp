#include <bits/stdc++.h>

using namespace std;

unordered_set<int> a[100000 + 5];

int main() {
    srand(time(0));
    for (int T = 0; T < 20; T ++) {
        fprintf(stderr, "T=%d\n", T);
        char fn[100];
        sprintf(fn, "data/data%d.in", T);
        freopen(fn, "w", stdout);

        int N = 100000 - (T & 1);
        int M = 100000;
        int SK = 200000;
        int X, Y;
        do {
            do {
                X = (rand() << 15 | rand()) % N + 1;
            } while ((X & 1) != (T >> 1 & 1));
            do {
                Y = (rand() << 15 | rand()) % N + 1;
            } while ((Y & 1) != (T >> 2 & 1));
            if (T >= 16) Y = X;
        } while (T < 16 && (X < Y) != (T >> 3 & 1));
        for (int i = 1; i <= SK; i ++) {
            int x, y;
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % M + 1;
            } while (a[x].count(y));
            a[x].insert(y);
        }

        printf("%d %d\n", N, M);
        printf("%d %d\n", X, Y);
        for (int i = 1; i <= N; i ++) {
            string s = to_string(a[i].size()) + " ";
            for (int y: a[i]) {
                s += to_string(y) + " ";
            }
            s.back() = '\n';
            printf("%s", s.c_str());
            a[i].clear();
        }
        fclose(stdout);
    }
    return 0;
}