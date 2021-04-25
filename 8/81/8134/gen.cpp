#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_K = 200 + 5;

int N, K, K2;
int a[MAX_N];
int b[MAX_K][MAX_N];
int p[MAX_N][MAX_N];

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());

    for (int C = 1; C <= 20; C ++) {
        N = C <= 6 ? 11 + C >> 1 :
            C <= 10 ? 6 + C : 
            1000;
        K = 11 <= C && C <= 12 ? 2 : 200;
        K -= C & 1;
        printf("C=%d, N=%d, K=%d\n", C, N, K);
        K2 = K + 1 >> 1;
        for (int i = 1; i <= N; i ++) {
            int j = rand() % i + 1;
            a[i] = a[j], a[j] = i;
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j < i; j ++) {
                p[a[i]][a[j]] = 0;
            }
            for (int j = i + 1; j <= N; j ++) {
                p[a[i]][a[j]] = K;
            }
        }
        for (int k = 1; k <= K; k ++) {
            for (int i = 1; i <= N; i ++) {
                b[k][i] = a[i];
            }
        }
        for (int r = 1; r <= N * K * 20; r ++) {
            int k = rand() % K + 1;
            int i = rand() % N + 1;
            int j = rand() % N + 1;
            if (i < j) swap(i, j);
            int *bk = b[k];
            int t = bk[i];
            for (; i > j; i --) {
                if (p[bk[i - 1]][t] > K2) {
                    bk[i] = bk[i - 1];
                    bk[i - 1] = t;
                    p[bk[i]][t] --;
                    p[t][bk[i]] ++;
                } else {
                    t = bk[i - 1];
                }
            }
        }
        if (C == 20) {
            for (int r = 1; r <= N * K * 20; r ++) {
                int k = rand() % K + 1;
                int i = rand() % N + 1;
                int j = rand() % N + 1;
                if (i < j) swap(i, j);
                int *bk = b[k];
                int t = bk[i];
                for (; i > j; i --) {
                    bk[i] = bk[i - 1];
                    p[bk[i]][t] --;
                    p[t][bk[i]] ++;
                }
                bk[i] = t;
            }
        }

        static char fn[100];
        sprintf(fn, "data/data%d.in", C);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d\n", N, K);
        for (int k = 1; k <= K; k ++) {
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", b[k][i], i < N ? ' ' : '\n');
            }
        }
        fclose(f);
        
        sprintf(fn, "my-1.exe < data/data%d.in > data/data%d.out", C, C);
        system(fn);
    }
    return 0;
}