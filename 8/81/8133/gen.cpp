#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
char a[MAX_N], b[MAX_N], c[MAX_N], fn[100];

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());

    for (int C = 1; C <= 20; C ++) {
        N = C <= 4 ? 3 + C :
            C <= 8 ? 18 :
            C <= 12 ? 5000 :
            200000;
        for (int i = N; i >= 1; i --) {
            int t = rand() % 6, ai, bi, ci;
            while (1) {
                ai = rand() % 10;
                bi = rand() % 10;
                ci = rand() % 10;
                if (t == 0 && ai + bi - ci == 0) break;
                if (t == 1 && ai + bi - ci == -1) break;
                if (t == 2 && ai + bi - ci == 10) break;
                if (t == 3 && ai + bi - ci == 9) break;
                if (t >= 4) break;
            }
            a[i] = ai + '0';
            b[i] = bi + '0';
            c[i] = ci + '0';
        }
        
        sprintf(fn, "data/data%d.in", C);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n%s\n%s\n%s\n", N, a + 1, b + 1, c + 1);
        fclose(f);

        memset(a, 0, sizeof(a));
        memset(b, 0, sizeof(b));
        memset(c, 0, sizeof(c));
    }
    return 0;
}