#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9124);
int pid;
char fn[100];

const int MAX_N = 1000000 + 5;
int T, N;
int a[MAX_N], p[MAX_N];

void gen1() {
    static int g[105], sg[105], tg[105];
    const int N_ = 31;
    g[0] = 1;
    for (int i = 1; i <= N_; i ++) {
        for (int j = i; j <= N_; j ++) {
            g[j] += g[j - i];
        }
        sg[i] = sg[i - 1] + g[i];
        tg[i] = tg[i - 1] + g[i] * i;
        fprintf(stderr, "i=%d,g=%d,sg=%d,tg=%d\n", i, g[i], sg[i], tg[i]);
    }
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    T = sg[N_];
    fprintf(f, "%d\n", T);
    static int c[100 + 5], nc;
    function<void(int,int)> dfs = [&] (int n, int m) {
        if (n == 0) {
            // for (int i = 1; i <= nc; i ++) {
            //     fprintf(stderr, "%d%c", c[i], i < nc ? ' ' : '\n');
            // }
            shuffle(p + 1, p + 1 + N, Rand);
            for (int i = 1, k = 0; i <= nc; i ++) {
                for (int j = 1; j <= c[i]; j ++) {
                    a[++ k] = p[i];
                }
            }
            shuffle(a + 1, a + 1 + N, Rand);
            fprintf(f, "%d\n", N);
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
            }
        }
        if (m == 0) return;
        if (m > n) {
            dfs(n, n);
        }
        else {
            c[++ nc] = m;
            dfs(n - m, m);
            nc --;
            dfs(n, m - 1);
        }
    };
    for (N = 1; N <= N_; N ++) {
        p[N] = N;
        nc = 0;
        dfs(N, N);
    }
    fclose(f);
}
void gen2(int T_) {
    T = T_;
    vector<int> n(T, 1);
    for (int i = T + 1; i <= 1e6; i ++) {
        int j = Rand() % T;
        if (Rand() & 2) j = Rand() % 5;
        j = min(j, T - 1);
        n[j] ++;
    }
    shuffle(n.begin(), n.end(), Rand);
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", T);
    for (int n_: n) {
        N = n_;
        int m = Rand() % N + 1;
        vector<int> c(m, 1);
        for (int i = m + 1; i <= N; i ++) {
            int j = Rand() % m + 1;
            if (Rand() & 2) j = Rand() % 5;
            j = min(j, m - 1);
            c[j] ++;
        }
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 0, k = 0; i < m; i ++) {
            for (int j = 0; j < c[i]; j ++) {
                a[++ k] = p[i + 1];
            }
        }
        shuffle(a + 1, a + 1 + N, Rand);
        
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
    }
    fclose(f);
}

int main() {
    gen1();
    gen2(100000);
    gen2(1000);
    gen2(10);
    gen2(1);
    return 0;
}