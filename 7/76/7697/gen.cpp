#include <bits/stdc++.h>

using namespace std;

int X, P;
pair<int,int> p[1 << 20];

int main() {
    srand(time(0));
    X = 30000;
    for (int i = X - 1; i * i * 2 > X * X; i --) {
        int j = sqrt(X * X - i * i);
        p[++ P] = make_pair(i, j);
        p[++ P] = make_pair(i, -j);
        p[++ P] = make_pair(j, i);
        p[++ P] = make_pair(j, -i);
        p[++ P] = make_pair(-i, j);
        p[++ P] = make_pair(-i, -j);
        p[++ P] = make_pair(-j, i);
        p[++ P] = make_pair(-j, -i);
    }
    fprintf(stderr, "P=%d\n", P);

    for (int T = 1; T <= 10; T ++) {
        int N = T <= 3 ? 200 : 
                T <= 6 ? 2000 :
                200000;
        string fn = "data/data" + to_string(T) + ".in";
        FILE *f = fopen(fn.c_str(), "wb");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= P; i ++) {
            int j = (rand() << 15 | rand()) % i + 1;
            swap(p[i], p[j]);
        }

        int n = min(N, P);
        n = (rand() << 15 | rand()) % (n / 3) + (n / 3);
        set<pair<int,int>> ps;
        for (int i = 1; i <= N; i ++) {
            int x, y;
            if (i <= n) {
                x = p[i].first;
                y = p[i].second;
            } else {
                do {
                    x = (rand() << 15 | rand()) % (X + X + 1) - X;
                    y = (rand() << 15 | rand()) % (X + X + 1) - X;
                } while (x * x + y * y > 0.99 * X * X || ps.count(make_pair(x, y)));
            }
            fprintf(f, "%d %d\n", x, y + x * x);
            ps.insert(make_pair(x, y));
        }
        fclose(f);
        ps.clear();
    }
    return 0;
}