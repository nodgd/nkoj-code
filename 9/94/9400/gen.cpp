#include <bits/stdc++.h>

using namespace std;

int pid;
char fn[1000];
mt19937 Rand(9400);

const int MAX_N = 2000 + 5;
int N, M_, M;
pair<int,int> e[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    M = Rand() % M_ + 1;
    fprintf(f, "%d %d\n", N, M);
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(e + 1, e + N, Rand);
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = p[e[i].first];
        int y = p[e[i].second];
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
}
void gen_line() {
    for (int i = 1; i < N; i ++) {
        e[i] = make_pair(i, i + 1);
    }
    gen_write();
}
void gen_star() {
    for (int i = 1; i < N; i ++) {
        e[i] = make_pair(1, i + 1);
    }
    gen_write();
}
void gen_binary() {
    for (int i = 1; i < N; i ++) {
        e[i] = make_pair(i + 1 >> 1, i + 1);
    }
    gen_write();
}
void gen_rand() {
    for (int i = 1; i < N; i ++) {
        int j = Rand() % i + 1;
        e[i] = make_pair(j, i + 1);
    }
    gen_write();
}
void gen_mix() {
    for (int i = 1; i < N; i ++) {
        int x = i + 1, y;
        if (x <= N * 0.25) y = x >> 1;
        else if (x <= N * 0.5) y = x - 1;
        else if (x <= N * 0.75) y = Rand() % 5 + 1;
        else y = Rand() % (x - 1) + 1;
        y = min(max(y, 1), x - 1);
        e[i] = make_pair(x, y);
    }
    gen_write();
}

int main() {
    N = 5, M_ = 3e7;
    gen_line();
    gen_star();
    gen_binary();
    gen_rand();
    gen_mix();

    N = 50, M_ = 2e3;
    gen_line();
    gen_star();
    gen_binary();
    gen_rand();
    gen_mix();

    N = 200, M_ = 2e3;
    gen_line();
    gen_star();
    gen_binary();
    gen_rand();
    gen_mix();

    N = 2000, M_ = 3e7;
    gen_line();
    gen_star();
    gen_binary();
    gen_rand();
    gen_mix();
    return 0;
}