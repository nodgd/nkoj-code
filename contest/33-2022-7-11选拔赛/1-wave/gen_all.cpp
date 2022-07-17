#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x00001c);
int pid;
char fn[1000];

const int MAX_N = 2000 + 5;

int N, M, K, A;
int a[MAX_N], b[MAX_N], c[MAX_N], d[MAX_N];

void gen() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = pid == 1 ? 10 :
        pid == 2 ? 20 :
        pid <= 8 ? 100 :
        pid <= 13 ? 600 :
        2000;
    A = 1e9;

    if (pid == 4 || pid == 9 || pid == 14 || pid == 15) {
        K = 1;
        c[1] = Rand() % (N / 3) + 1;
    } else if (pid == 5 || pid == 10 || pid == 16 || pid == 17) {
        K = 5;
        for (int i = 1; i <= N; i ++) {
            c[i] = Rand() % (N / 7) + 1;
        }
    } else if (pid == 6 || pid == 11 | pid == 18 || pid == 19) {
        M = Rand() % (N / 3) + N / 3;
        K = M - 1;
        for (int i = 1; i <= K; i ++) {
            c[i] = 1;
        }
    } else {
        M = Rand() % (N / 3) + N / 3;
        int t = Rand() % 10 + 1;
        b[2] = 1;
        for (int i = 3; i <= M; i ++) {
            b[i] = b[i - 1];
            if (Rand() % t == 0) {
                b[i] = -b[i];
            }
        }
        K = 0 ;
        for (int i = 2; i <= M; i ++) {
            if (b[i] != b[i - 1]) {
                c[++ K] = 0;
            }
            c[K] ++;
        }
    }

    M = 1;
    for (int i = 1; i <= K; i ++) {
        for (int j = 1; j <= c[i]; j ++) {
            b[M + j] = i & 1 ? 1 : -1;
        }
        M += c[i];
    }
    fprintf(stderr, "pid=%d, N=%d, M=%d, K=%d\n", pid, N, M, K);

    for (int i = 1; i <= K; i ++) {
        d[i] = c[i];
    }
    for (int i = 1; i <= N - 1 - M; i ++) {
        d[Rand() % K + 1] ++;
    }
    a[1] = Rand() % (A / 10 * 2 + 1) - A / 10;
    for (int i = 1, l = 2, r; i <= K; i ++, l = r + 1) {
        r = l + d[i] - 1;
        if (i & 1) {
            for (int j = l; j <= r; j ++) {
                a[j] = Rand() % (A - a[l - 1] + 1) + a[l - 1];
                if (Rand() % 30 == 0) a[j] = a[j - 1];
            }
            sort(a + l, a + r + 1);
        } else {
            for (int j = l; j <= r; j ++) {
                a[j] = Rand() % (a[l - 1] + A + 1) - A;
                if (Rand() % 30 == 0) a[j] = a[j - 1];
            }
            sort(a + l, a + r + 1, greater<int>());
        }
        if (d[i] - c[i] > 1 && Rand() % 5 == 1) {
            int j = Rand() % (r - l + 1) + l;
            a[j] = Rand() % (A * 2 + 1) - A;
        }
    }


    fprintf(f, "%d %d\n", N, K);
    for (int i = 1; i <= K; i ++) {
        fprintf(f, "%d%c", c[i], i < K ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
}

int main() {
    for (int i = 1; i <= 25; i ++) {
        gen();
    }
    return 0;
}