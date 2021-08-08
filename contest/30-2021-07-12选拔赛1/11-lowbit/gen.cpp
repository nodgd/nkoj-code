#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N], b[MAX_N];

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());

    for (int T = 1; T <= 2; T ++) {
        N = 100000;
        if (T & 1) N -= rand() % (N / 20);
        
        for (int i = 1; i <= N; i ++) {
            a[i] = (rand() << 15 | rand()), a[i] += a[i] == 0;
            b[i] = (rand() << 15 | rand()), b[i] += b[i] == 0;
            if (a[i] > b[i]) swap(a[i], b[i]);
        }
        if (T <= 2) {
            for (int i = 1; i <= N; i ++) {
                a[i] = a[1];
                do b[i] = (rand() << 15 | rand());
                while (b[i] < a[i]);
            }
            for (int i = 1; i <= 100; i ++) {
                int j = (rand() << 15 | rand()) % N + 1;
                b[j] = a[j];
            }
        } else if (T <= 4) {
            for (int i = 1; i <= N; i ++) a[i] &= 0x3ff, a[i] += a[i] == 0;
            for (int i = 1; i <= N; i ++) b[i] = 0x3fffffff;
        } else if (T <= 5) {
            for (int i = 1; i <= N; i ++) b[i] = 0x3fffffff;
            for (int i = 1; i <= 100; i ++) {
                int j = (rand() << 15 | rand()) % N + 1;
                a[j] = b[j];
            }
        } else {
            for (int i = 1; i <= 100; i ++) {
                int j = (rand() << 15 | rand()) % N + 1;
                a[j] = b[j];
            }
        }

        static char fn[100];
        sprintf(fn, "data/%d.in", T);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
        }
        fclose(f);

        sprintf(fn, "my-1.exe < data/%d.in > data/%d.ans", T, T);
        system(fn);
    }



}