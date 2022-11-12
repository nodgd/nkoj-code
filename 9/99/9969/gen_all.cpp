#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9969);
int pid;
char fn[100];
const int MAX_N = 200000 + 5;

int N, M, K;
int a[MAX_N];
pair<int,int> e[MAX_N];

void gen(int N_, string M_, int K_, string ty) {
    N = N_;
    M = M_ == "n-1" ? N - 1: N;
    K = K_;

    if (ty.find("1") != -1) {
        for (int i = 1; i <= N; i ++) {
            a[i] = 50;
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % 99 + 1;
            if (Rand() % 10000 == 0) a[i] = 0;
            if (Rand() % 10000 == 0) a[i] = 100;
        }
    }

    if (ty.find("2") != -1) {
        for (int i = 1; i <= N; i ++) {
            e[i] = make_pair(i, i + 1);
        }
    } else {
        for (int i = 1; i < N; i ++) {
            int x = i + 1;
            int y = x <= N * 0.25 ? x >> 1 :
                    x <= N * 0.50 ? x - 1 :
                    x <= N * 0.75 ? 1 :
                    Rand() % (x - 1) + 1;
            e[i] = make_pair(x, y);
        }
        if (M == N) {
            int x, y;
            do {
                x = Rand() % (N / 4) + 1;
                y = Rand() % (N / 4) + 1 + N / 4;
            } while (y > N || x == y);
            e[N] = make_pair(x, y);
        }
    }

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        a[i] = i;
    }
    if (ty.find("2") == -1) {
        shuffle(a + 1, a + 1 + N, Rand);
    }
    for (int i = 1; i <= M; i ++) {
        int x = a[e[i].first];
        int y = a[e[i].second];
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}


int main() {
    gen(16, "n-1", 5, "1");
    gen(50, "n-1", 3, "12");
    gen(50, "n-1", 5, "1");
    gen(500, "n-1", 1, "");

    gen(200000, "n-1", 3, "12");
    gen(200000, "n-1", 2, "2");
    gen(200000, "n-1", 4, "");
    
    gen(16, "n", 3, "");
    gen(500, "n", 3, "");
    gen(50000, "n", 2, "");
    
    gen(200000, "n", 4, "1");
    gen(200000, "n", 5, "");
    gen(200000, "n", 5, "");
    
    return 0;
}