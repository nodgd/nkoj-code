#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1830d);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

int N, p[MAX_N];
pair<int,int> e[MAX_N];

void gen_one(int N_, int Ty, FILE *&f) {
    N = N_;
    for (int i = 1; i < N; i ++) {
        int x = i + 1;
        int y = Rand() % i + 1;
        if (Ty == 2) y = x >> 1;
        if (Ty == 3) y = x - 1 - Rand() % 5;
        if (Ty == 4) y = Rand() % 10 ? 1 : x - 1;
        if (Ty == 5) y = Rand() % 10 ? x - 1 : 1;
        y = max(min(y, x - 1), 1);
        e[i] = make_pair(x, y);
    }
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + N, Rand);
    fprintf(f, "%d\n", N);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
}

void gen_small() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 10000;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int n = 20;
        for (; n > 1 && Rand() & 1; n --);
        int ty = Rand() % 5 + 1;
        gen_one(n, ty, f);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_big(int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "1\n");
    gen_one(2e5, Ty, f);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_small();
    gen_big(1);
    gen_big(1);
    gen_big(2);
    gen_big(3);
    gen_big(3);
    gen_big(4);
    gen_big(4);
    gen_big(5);
    gen_big(5);
    return 0;
}