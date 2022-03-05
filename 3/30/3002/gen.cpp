#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9185);

int pid;
char fn[100];

const int MAX_N = 100000 + 5;

int N, M;
int fath[MAX_N];

int main() {
    for (pid = 1; pid <= 10; pid ++) {
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");

        N = pid <= 3 ? 200 :
            pid <= 5 ? 5000 :
            100000;
        M = N;
        fprintf(f, "%d %d\n", N, M); 
        for (int i = 2; i <= N; i ++) {
            int j = i - 1;
            if (i > N * 0.25) j = Rand() % 3 + 1;
            if (i == N * 0.50 + 1) j = N * 0.25;
            if (i >= N * 0.50 + 2) j = (i - N / 2) / 2 + N / 2;
            if (i > N * 0.75) j = Rand() % (i - 1) + 1;
            j = max(1, min(i - 1, j));
            fprintf(f, "%d%c", j, i < N ? ' ' : '\n');
        }
        
        for (int i = 1; i <= M; i ++) {
            int l = Rand() % N + 1;
            int r = Rand() % N + 1;
            if (l > r) swap(l, r);
            int x = Rand() % N + 1;
            fprintf(f, "%d %d %d\n", l, r, x);
        }
        fclose(f);
    }
    return 0;
}