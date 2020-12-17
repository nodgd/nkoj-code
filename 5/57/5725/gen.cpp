#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q, S;
int r[MAX_N];
int t[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    for (int T = 1; T <= 10; T ++) {
        static char fn[100];
        sprintf(fn, "data/data%d.in", T);
        FILE *f = fopen(fn, "wb");


        N = T <= 2 ? 1000 : 100000;
        Q = T <= 2 ? 1000 : 100000;
        if (T & 1) N -= rand() % 100;
        else Q -= rand() % 100;
        int S = 1e9;

        int X = (rand() << 15 | rand()) % (S / N * 5) + (S / N * 5) + 1;
        if (5 <= T && T <= 6) X = (rand() << 15 | rand()) % (S / N / 3) + 1;
        set<int> s;
        for (int i = 1; i <= N; i ++) {
            while (1)  {
                r[i] = (rand() << 15 | rand()) % S + 1;
                if (T < 5 || T > 6) {
                    if (!s.count(r[i])) break;
                } else {
                    auto it = s.lower_bound(r[i] - X + 1);
                    if (it == s.end() || *it >= r[i] + X) break;
                }
            }
            s.insert(r[i]);
        }
        sort(r + 1, r + 1 + N);
        s.clear();
        for (int i = 1; i <= Q; i ++) {
            do  {
                t[i] = (rand() << 15 | rand()) % (S + 1);
            } while (s.count(t[i]));
            s.insert(t[i]);
        }
        sort(t + 1, t + 1 + Q);
        s.clear();

        fprintf(f, "%d\n%d\n", X, N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", r[i], i < N ? ' ' : '\n');
        }
        fprintf(f, "%d\n", Q);
        int a0 = (rand() << 15 | rand()) % (X + 1);
        for (int i = 1; i <= Q; i ++) {
            int a = (rand() << 15 | rand()) % (X + 1);
            if (3 <= T && T <= 4) a = a0;
            fprintf(f, "%d %d\n", t[i], a);
        }
        fclose(f);
    }
    return 0;
}