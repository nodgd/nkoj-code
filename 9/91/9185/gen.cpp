#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9185);

int pid;
char fn[100];

const int MAX_N = 200000 + 5;

int N, D, M, A, B;
int fath[MAX_N], dep[MAX_N], p[MAX_N];
int a[MAX_N], b[MAX_N];

int main() {
    for (pid = 1; pid <= 20; pid ++) {
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");

        N = pid <= 2 ? 10 :
            pid <= 6 ? 1000 :
            pid <= 16 ? 30000 :
            200000;
        A = 100000;
        B = A / 100;
        dep[1] = D = 0;
        for (int i = 2; i <= N; i ++) {
            int j = i >> 1;
            if (i > N * 0.25) j = i - 1;
            if (i > N * 0.50) j = Rand() % 3 + 1;
            if (i > N * 0.75) j = Rand() % (i - 1) + 1;
            fath[i] = j;
            dep[i] = dep[j] + 1;
            D = max(D, dep[i]);
        }
        
        if (pid == 3 || pid == 7 || pid == 8 || pid == 17) {
            M = -1;
        } else if (pid == 4 || pid == 9 || pid == 10 || pid == 18) {
            int ml = D * 0.25, mr = ceil(D * 0.75);
            M = Rand() % (mr - ml + 1) + ml;
        } else if (pid <= 2) {
            M = Rand() % (D + 1);
        } else if (pid == 11) {
            M = min(D << 1, N - 1);
        } else {
            M = 20 + Rand() % 11;
        }

        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 1; i <= N; i ++) {
            b[i] = Rand() % B + 1;
            a[i] = Rand() % A + 1;
            while (M == -1 && a[i] < b[i] * 0.1) {
                a[i] = Rand() % A + 1;
            }
        }

        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
        }
        for (int i = 2; i <= N; i ++) {
            int x = p[i], y = p[fath[i]];
            if (Rand() & 1) swap(x, y);
            fprintf(f, "%d %d\n", x, y);
        }
        fclose(f);
    }
    return 0;
}