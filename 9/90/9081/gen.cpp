#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int pid;
char fn[100];
FILE *f;

const int MAX_N = 500000 + 5;
int T, N, a[MAX_N];

void open_file() {
    sprintf(fn, "data/%d.in", ++ pid);
    f = fopen(fn, "w");
}

void gen1() {
    static int c[31][31];
    c[0][0] = 1;
    for (int i = 1; i <= 30; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
        }
    }
    int ST = 0;
    for (int i = 1; i <= 8; i ++) {
        int ci = c[i * 2 - 1][i - 1];
        ST += ci;
        // printf("i=%d, ci=%d, ST=%d\n", i, ci, ST);
    }

    function<void(int)> dfs = [&] (int i) {
        if (i > N) {
            if (!T) {
                fclose(f);
                open_file();
                T = min(ST, 100), ST -= T;
                fprintf(f, "%d\n", T);
            }
            T --;
            fprintf(f, "%d\n", N);
            for (int j = 1; j <= N; j ++) {
                fprintf(f, "%d%c", a[j], j < N ? ' ' : '\n');
            }
        } else {
            for (a[i] = a[i - 1]; a[i] <= N; a[i] ++) {
                dfs(i + 1);
            }
        }
    };

    T = min(ST, 100), ST -= T;
    open_file();
    fprintf(f, "%d\n", T);
    a[0] = 1;
    for (N = 1; N <= 8; N ++) {
        dfs(1);
    }
    fclose(f);
}

void gen2(int N_) {
    open_file();
    N = N_;
    T = 100;
    if (T * N > 500000) T = 500000 / N;
    fprintf(f, "%d\n", T);
    for (int t = 1; t <= T; t ++) {
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % N + 1;
        }
        sort(a + 1, a + 1 + N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
    }
    fclose(f);
}

int main() {
    Rand.seed(9081 * 9081);

    gen1();
    gen2(60);
    gen2(500);
    gen2(4000);
    gen2(30000);
    gen2(200000);
    gen2(166666);


}