#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int T = 1; T <= 10; T ++) {
        fprintf(stderr, "T=%d\n", T);
        int N = T <= 2 ? 20 :
                T <= 6 ? 200 :
                2000;
        int M = 3 <= T && T <= 4 ? 20 :
                T <= 6 ? 200 :
                T <= 8 ? 800 :
                2000;

        static char fn[100];
        sprintf(fn, "data/data%d.in", T);
        FILE *f = fopen(fn, "wb");

        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int b = rand() % 2;
            fprintf(f, "%d%c", b, i < N ? ' ' : '\n');
        }
        fprintf(f, "%d\n", M);
        if (T < 7 || T > 8) {
            set<pair<int,int>> s;
            for (int i = 1; i <= M; i ++) {
                int l, r;
                do {
                    l = (rand() << 15 | rand()) % N + 1;
                    r = (rand() << 15 | rand()) % N + 1;
                    if (l > r) swap(l, r);
                } while (T > 4 && r - l > N / 10 || s.count(make_pair(l, r)));
                fprintf(f, "%d %d\n", l, r);
                s.insert(make_pair(l, r));
            }
        } else {
            static int vis[2005];
            for (int i = 1; i <= M; i ++) {
                int l, r, s = 0;
                do {
                    l = (rand() << 15 | rand()) % (N - 5) + 1;
                    for (r = l; r <= N && rand() % 100 <= 55; r ++);
                    s = 0;
                    for (int i = l; i <= r; i ++) s += vis[i] == T;
                } while (s);
                for (int i = l; i <= r; i ++) vis[i] = T;
                fprintf(f, "%d %d\n", l, r);
            }
        }
        fclose(f);
    }
    return 0;
}