#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9419);
int pid;
char fn[100];

const int MAX_N = 20 + 5;
const int MAX_2N = 1 << 20 | 5;

int N, M, A;
int s[MAX_2N];
char vis[MAX_2N];

void gen() {
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 0; i < 1 << N; i ++) {
        vis[i] = 0;
    }
    for (int j = 1; j <= M; j ++) {
        do {
            s[j] = Rand() & (1 << N) - 1;
        } while (vis[s[j]] || s[j] == 0);
        vis[s[j]] = 1;
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int a = -1;
            if (s[j] >> i & 1) {
                a = Rand() % (A + 1);
            }
            fprintf(f, "%d%c", a, j < M ? ' ' : '\n');
        }
    }
    fclose(f);
}

int main() {
    N = 4, M = 10, A = 20;
    gen();
    N = 10, M = 20, A = 100;
    gen();
    N = 10, M = 1000, A = 1e6;
    gen();
    N = 15, M = 1e4, A = 1e9;
    gen();
    N = 20, M = 1e5, A = 1e9;
    gen();
    N = 20, M = 1e6, A = 1e9;
    gen();
    return 0;
}