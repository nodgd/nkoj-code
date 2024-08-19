#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11129);
int pid;
char fn[1000];

const int MAX_N = 50 + 5;

void gen_one(int N, int K, int Ty = 1) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int W = 100;
    static int d[MAX_N], w[MAX_N][MAX_N], fath[MAX_N];
    for (int i = 1; i <= N; i ++) {
        d[i] = 0;
        fath[i] = i;
        for (int j = i + 1; j <= N; j ++) {
            w[i][j] = Rand() % W + 1;
        }
    }
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    for (int i = 1; i < N; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            for (int j = 1; j < Ty; j ++) {
                int x_ = Rand() % N + 1;
                x = min(x, x_);
            }
            y = Rand() % N + 1;
        } while (get_fath(x) == get_fath(y));
        d[x] ++, d[y] ++;
        fath[get_fath(x)] = get_fath(y);
    }

    fprintf(f, "%d %d\n", N, K);
    for (int i = 1; i <= K; i ++) {
        if (pid == 21) d[i] = N - 1 - Rand() % 10;
        fprintf(f, "%d%c", d[i], i < K ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            fprintf(f, "%d%c", w[i][j], j < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2, 1);
    gen_one(3, 1);
    gen_one(3, 2);
    gen_one(5, 3);
    gen_one(6, 5);
    gen_one(10, 1);
    gen_one(10, 2);
    gen_one(10, 3);
    gen_one(10, 4);
    gen_one(10, 5);
    gen_one(10, 5, 5);
    gen_one(10, 5, 20);
    gen_one(50, 1);
    gen_one(50, 2);
    gen_one(50, 3);
    gen_one(50, 4);
    gen_one(50, 5);
    gen_one(50, 5, 5);
    gen_one(50, 5, 20);
    gen_one(50, 5, 80);
    gen_one(50, 5, 80);
    return 0;
}