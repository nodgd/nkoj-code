#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q, K, op;
int a[MAX_N];
int b[35];

int main() {
    srand(time(0));
    for (int T = 1; T <= 10; T ++) {
        N = T <= 2 ? 100 :
            T <= 6 ? 2000 :
            100000;
        Q = N;
        K = T - 1 & 2 ? 10 : 30;
        op = ~T & 1;
        if (rand() % 2) {
            N -= rand() % (N / 30);
        } else {
            Q -= rand() % (Q / 30);
        }
        for (int i = 1; i <= K; i ++) {
            int j = rand() % i;
            b[i - 1] = b[j], b[j] = i - 1;
        }
        
        for (int i = 1; i <= N; i ++) {
            a[i] = (1 << K) - 1;
            if (i <= N * 0.25) {
                a[i] ^= 1 << rand() % K;
            } else if (i <= N * 0.50) {
                for (int j = 0; j < 5 && rand() % 3 == 0; j ++) {
                    a[i] ^= 1 << b[j];
                }
            } else if (i <= N * 0.75) {
                a[i] = a[i - 1] ^ 1 << b[rand() % 5];
            } else {
                a[i] = a[i - 1] ^ 1 << rand() % (K / 2);
            }
            a[i] &= (1 << K) - 1;
        }

        string fn = "data/data" + to_string(T) + ".in";
        FILE *f = fopen(fn.c_str(), "w");
        fprintf(f, "%d %d\n", N, op);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        fprintf(f, "%d\n", Q);
        for (int i = 1; i <= Q; i ++) {
            int l = rand() << 15 | rand();
            int r = rand() << 15 | rand();
            fprintf(f, "%d %d\n", l, r);
        }
        fclose(f);
    }
    return 0;
}