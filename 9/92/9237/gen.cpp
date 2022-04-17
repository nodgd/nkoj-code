#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9237);
char fn[100];

const int MAX_N = 50000 + 5;
int N, Q, A;
int a[MAX_N], b[MAX_N << 1];
int p[MAX_N];

int main() {
    for (int pid = 0; pid <= 10; pid ++) {
        N = pid <= 2 ? 1000 :
            pid == 3 ? 10000 :
            pid == 5 || pid == 6 ? 30000 :
            50000;
        Q = pid == 1 || pid == 4 ? 0 :
            pid == 2 ? 1000 :
            pid == 3 ? 10000 :
            pid == 5 || pid == 6 ? 30000 :
            50000;
        A = 1000000000;

        if (pid == 0) {
            N = 1000;
            Q = 1000;
            A = 100000;
        }

        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A + 1);
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N << 1; i ++) {
            b[i] = Rand() % (A + 1);
        }
        sort(b + 1, b + 1 + N + N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
        }
        fprintf(f, "%d\n", Q);
        for (int i = 1; i <= Q; i ++) {
            int k, x;
            if (i <= Q * 0.7) {
                k = i;
                x = b[i + N];
            } else {
                k = Rand() % N + 1;
                x = Rand() % (A / 1000 + 1);
                if (Rand() & 1) x = A - x;
            }
            b[k] = x;
            fprintf(f, "%d %d\n", k, x);
        }
        fclose(f);
    }
    return 0;
}