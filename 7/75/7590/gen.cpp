#include <bits/stdc++.h>

using namespace std;

set<int> es[200005];
int bn, b[35];

int main() {
    srand(time(0));
    for (int T = 1; T <= 10; T ++) {
        string fn = "data/data" + to_string(T) + ".in";
        freopen(fn.c_str(), "w", stdout);

        int N = T <= 2 ? 20 :
                T <= 4 ? 200 :
                200000;
        int A = N / 2, B = N - A;
        int M = N + (rand() << 15 | rand()) % (N >> 1);
        if (T == 6 || T == 7) M = N - 1;
        int Q = T <= 4 ? 100 : 
                100000;
        printf("%d %d %d\n", A, B, M);

        int V = (1 << 30) - 1;
        bn = 12;
        for (int i = 1; i <= bn; i ++) {
            b[i] = (rand() << 15 | rand()) % V + 1;
        }
        for (int i = 1; i <= N; i ++) {
            int v = 0;
            for (int j = 0; j <= bn; j ++) {
                v ^= rand() % 1007 % 2 ? b[j] : 0;
            }
            v = T == 5 ? 1 : T;
            printf("%d%c", v, i < N ? ' ' : '\n');
            es[i].clear();
        }

        for (int i = 1, x, y; i <= M; i ++) {
            if (i <= A) {
                x = i, y = i + A;
            } else if (i < N) {
                x = i - A + 1, y = i;
            } else {
                do {
                    x = (rand() << 15 | rand()) % A + 1;
                    y = (rand() << 15 | rand()) % B + A + 1;
                } while (es[x].count(y));
            }
            printf("%d %d\n", x, y);
            es[x].insert(y);
        }

        printf("%d\n", Q);
        for (int i = 1; i <= Q; i ++) {
            int u = (rand() << 15 | rand()) % N + 1;
            int v = (rand() << 15 | rand()) % N + 1;
            int x = (rand() << 15 | rand()) % V;
            printf("%d %d %d\n", u, v, x);
        }
        fclose(stdout);
    }
    return 0;
}