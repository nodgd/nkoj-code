#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10081);
int pid;
char fn[100];

const int MAX_N = 100000 + 5;

int N, K, fa[MAX_N], p[MAX_N];
pair<int,int> e[MAX_N];

void gen(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    for (int i = 2; i <= N; i ++) {
        int &j = fa[i]; 
        j = Rand() % (i - 1) + 1;
        if (pid % 5 == 4) {
            j = i - 1 - Rand() % 5;
            j = max(j, 1);
        } else if (pid % 5 == 0) {
            if (i <= N * 0.25) j = i >> 1;
            else if (i <= N * 0.50) j = 1;
            else if (i <= N * 0.75) j = i - 1 - Rand() % 4;
            else j = Rand() % (i - 1) + 1;
        }
        if (K == 4 && pid % 5 == 3) {
            if (i == N / 2 + 1) j = 1;
            if (i > N / 2 + 1) j = fa[i - N / 2] + N / 2;
        }
        int x = i, y = j;
        if (Rand() & 1) swap(x, y);
        e[i - 1] = make_pair(x, y);
    }
    shuffle(e + 1, e + N, Rand);
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    fprintf(f, "%d\n", N);
    for (int i = 1; i < N; i ++) {
        fprintf(f, "%d %d\n", p[e[i].first], p[e[i].second]);
    }
    fprintf(f, "%d\n", K);
    fclose(f);
    sprintf(fn, "my-1.exe data/%d.in data/%d.out", pid, pid);
    system(fn);
}

int main() {
    for (K = 1; K <= 10; K ++) {
        gen(10);
        gen(1000);
        gen(100000);
        gen(100000);
        gen(100000);
    }
    return 0;
}