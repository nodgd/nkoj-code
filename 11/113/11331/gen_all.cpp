#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11331);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d %d\n", N, 0);
    static pair<int,int> e[MAX_N];
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = i - 1 - Rand() % 5;
        if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        e[i - 1] = make_pair(i, j);
    }
    shuffle(e + 1, e + N, Rand);

    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = p[e[i].first];
        int y = p[e[i].second];
        if (Rand() & 1) swap(x, y);
        if (Ty == "line") x = i, y = i + 1;
        fprintf(f, "%d %d\n", x, y);
        e[i] = make_pair(x, y);
    }

    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i <= N - 2; i ++) {
        fprintf(f, "%d\n", p[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
    if (Ty == "0") return;

    sprintf(fn, "data/%d.in", pid);
    f = fopen(fn, "w");
    sprintf(fn, "data/%d.out", pid);
    FILE *fo = fopen(fn, "r");
    long long ans = 0;
    fprintf(f, "%d %d\n", N, 1);
    for (int i = 1; i < N; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    for (int i = 1; i <= N - 2; i ++) {
        long long x = p[i] ^ ans;
        fprintf(f, "%lld\n", x);
        fscanf(fo, "%lld %lld", &x, &ans);
    }
    fclose(f);
    fclose(fo);
}

int main() {
    gen_one(100, "0");
    gen_one(1000, "0");
    gen_one(2e5, "0");
    gen_one(2e5, "line");
    gen_one(2e5);
    gen_one(5e5);
}