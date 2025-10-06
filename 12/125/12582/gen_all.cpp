#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12582);
int pid;
char fn[1000];

const int MAX_N = 5000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static int p[MAX_N];
    static pair<int,int> e[MAX_N];

    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 2, j; i <= N; i ++) {
        if (Ty == "rand") j = Rand() % (i - 1) + 1;
        if (Ty == "line") j = i - 1;
        if (Ty == "star") j = 1;
        if (Ty == "zhua") j = Rand() % 30 ? i - 1 : 1;
        if (Ty == "heap") j = i >> 1;
        if (Ty == "high") j = i - 1 - Rand() % 5, j = max(j, 1);
        e[i - 1] = make_pair(i, j);
    }
    shuffle(e + 1, e + N, Rand);
    fprintf(fin, "%d\n", N);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 2) swap(x, y);
        fprintf(fin, "%d %d\n", p[x], p[y]);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, "rand");
    gen_one(2, "rand");
    gen_one(3, "rand");
    gen_one(4, "line");
    gen_one(4, "star");
    gen_one(5000, "rand");
    gen_one(5000, "line");
    gen_one(5000, "zhua");
    gen_one(5000, "heap");
    gen_one(5000, "high");
    return 0;
}