#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

typedef unsigned long long u64;

mt19937 Rand;
int pid;
FILE *f;
void open_file() {
    static char fn[100];
    sprintf(fn, "data/%d.in", ++ pid);
    f = fopen(fn, "w");
}
void close_file() {
    fclose(f);
}

int T, N;
int ap[MAX_N], as[MAX_N];
int a[MAX_N], g[MAX_N];

void dp() {
    int n = 0;
    ap[0] = 0;
    g[0] = 0;
    for (int i = 1; i <= N; i ++) {
        int j = lower_bound(g, g + n + 1, a[i]) - g;
        ap[i] = max(ap[i - 1], j);
        g[j] = a[i];
        n = max(n, j);
    }
    n = 0;
    as[N + 1] = 0;
    g[0] = N + 1;
    for (int i = N; i >= 1; i --) {
        int j = lower_bound(g, g + n + 1, a[i], greater<int>()) - g;
        as[i] = max(as[i + 1], j);
        g[j] = a[i];
        n = max(n, j);
    }
}

void gen1() {
    u64 s[20][20] = {}, M;
    s[0][0] = 1;
    T = 0;
    for (int i = 1; i <= 10; i ++) {
        u64 ss = 0;
        for (int j = 1; j <= i; j ++) {
            for (int k = j - 1; k < i; k ++) {
                s[i][j] += s[k][j - 1];
            }
            ss += s[i][j] * s[i][j];
        }
        // printf("i=%d, ss=%llu\n", i, ss);
        T += ss;
    }

    open_file();
    fprintf(f, "%d\n", T);
    int T_ = 0, SN = 0;
    for (N = 1; N <= 10; N ++) {
        vector<int> b[20];
        for (int i = 0; i <= N; i ++) b[i].clear();
        for (int i = 0; i < 1 << N - 1; i ++) b[__builtin_popcount(i)].push_back(i);
        for (int I = 0; I <= N; I ++) {
            for (int P: b[I]) {
                ap[1] = 1;
                for (int i = 2; i <= N; i ++) {
                    ap[i] = ap[i - 1] + (P >> i - 2 & 1);
                }
                for (int S: b[I]) {
                    as[N] = 1;
                    for (int i = N - 1; i >= 1; i --) {
                        as[i] = as[i + 1] + (S >> N - 1 - i & 1);
                    }

                    T_ ++;
                    SN += N;
                    fprintf(f, "%d\n", N);
                    for (int i = 1; i <= N; i ++) {
                        fprintf(f, "%d%c", ap[i], i < N ? ' ' : '\n');
                    }
                    for (int i = 1; i <= N; i ++) {
                        fprintf(f, "%d%c", as[i], i < N ? ' ' : '\n');
                    }
                }
            }
        }
    }
    close_file();
    printf("pid=%d, T=%d, SN=%d\n", pid, T, SN);
    assert(T == T_);
}

void gen2() {
    open_file();
    T = 20000;
    fprintf(f, "%d\n", T);
    int SN = 0;
    for (int t = 1; t <= T; t ++) {
        N = 20 - Rand() % 10;

        for (int i = 1; i <= N; i ++) {
            ap[i] = as[i] = 0;
        }
        ap[1] = as[N] = 1;
        for (int i = 2; i <= N; i ++) {
            int x = Rand() % 2;
            ap[i] = ap[i - 1] + x;
        }
        for (int i = 2, j; i <= ap[N]; i ++) {
            do j = Rand() % N + 1;
            while (as[j]);
            as[j] = 1;
        }
        for (int i = N - 1; i >= 1; i --) {
            as[i] += as[i + 1];
        }
        
        SN += N;
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", ap[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", as[i], i < N ? ' ' : '\n');
        }
    }
    printf("pid=%d, T=%d, SN=%d\n", pid, T, SN);
    fclose(f);
}

void gen3() {
    for (int t = 1; t <= 5; t ++) {
        open_file();
        T = 1;
        fprintf(f, "%d\n", T);
        for (int t = 1; t <= T; t ++) {
            N = 100000;
            for (int i = 1; i <= N; i ++) a[i] = i;
            shuffle(a + 1, a + 1 + N, Rand);
            dp();

            fprintf(f, "%d\n", N);
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", ap[i], i < N ? ' ' : '\n');
            }
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", as[i], i < N ? ' ' : '\n');
            }
        }
        printf("pid=%d, T=%d, N=%d\n", pid, T, N);
        close_file();
    }
}

void gen4() {
    T = 1;
    N = 100000;
    for (int t = 1; t <= 2; t ++) {
        open_file();
        dp();

        fprintf(f, "%d\n", T);
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", ap[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", as[i], i < N ? ' ' : '\n');
        }

        printf("pid=%d, T=%d, N=%d\n", pid, T, N);
        close_file();
        reverse(a + 1, a + 1 + N);
    }
}

void gen5() {
    T = 1;
    N = 100000;
    open_file();
    
    for (int i = 1; i <= N; i ++) ap[i] = as[i] = 0;
    ap[1] = as[N] = 1;
    int M = Rand() % (N / 2) + 1 + (N / 4);
    for (int i = 2, j; i <= M; i ++) {
        do j = Rand() % N + 1;
        while (ap[j]);
        ap[j] = 1;
        do j = Rand() % N + 1;
        while (as[j]);
        as[j] = 1;
    }
    for (int i = 2; i <= N; i ++) ap[i] += ap[i - 1];
    for (int i = N - 1; i >= 1; i --) as[i] += as[i + 1];

    fprintf(f, "%d\n", T);
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", ap[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", as[i], i < N ? ' ' : '\n');
    }

    printf("pid=%d, T=%d, N=%d\n", pid, T, N);
    close_file();
    reverse(a + 1, a + 1 + N);
}

int main() {
    Rand.seed(0x9080);

    gen1();
    gen2();
    gen3();
    gen4();
    gen5();


}