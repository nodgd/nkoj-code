#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    for (int T = 1; T <= 10; T ++) {
        int N = T == 1 ? 12 :
                T == 2 ? 15 : 
                T <= 4 ? 10 :
                T <= 5 ? 20 :
                100;
        int X = T <= 2 ? 20 :
                T <= 5 ? 1000 :
                10000000;

        static char fn[100];
        sprintf(fn, "data/data%d.in", T);
        FILE *f = fopen(fn, "wb");
        
        fprintf(f, "%d\n", N);
        if (T == 6) {
            int x = (rand() << 15 | rand()) % (X - N + 1) + 1;
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", x + i - 1, i < N ? ' ' : '\n');
            }
        } else {
            set<int> s;
            for (int i = 1; i <= N; i ++) {
                int x;
                do {
                    x = (rand() << 15 | rand()) % X + 1;
                } while (s.count(x));
                fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
                s.insert(x);
            }
        }


        fclose(f);
    }
    return 0;
}