#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11400);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    int q = Rand() % 70 + 16;
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % 100 < q;
        fprintf(f, "%d", x);
    }
    fprintf(f, "\n");

    static pair<int,int> e[MAX_N];
    static int p[MAX_N];
    for (int i = 2, j; i <= N; i ++) {
        if (Ty == "line") {
            j = i - 1;
        } else if (Ty == "long") {
            j = i - 1 - Rand() % 10;
            j = max(j, 1);
        } else if (Ty == "zhua") {
            j = i - 1;
            if (Rand() % 100 == 0) j = 1;
        } else if (Ty == "bin") {
            j = i >> 1;
            if (Rand() % 100 == 0) j -= Rand() % 3;
            j = max(j, 1);
        } else {
            j = i >> 1;
            if (i > N * 0.2) j = i - 1;
            if (i > N * 0.4) j = i - 1 - Rand() % 10;
            if (i > N * 0.6) j = Rand() % 3 + 1;
            if (i > N * 0.8) j = Rand() % (i - 1) + 1;
        }
        e[i - 1] = make_pair(i, j);
    }
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() % 2) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1000, "line");
    gen_one(1000, "long");
    gen_one(1000, "zhua");
    gen_one(1000, "bin");
    gen_one(1000, "mix");
    gen_one(200000, "line");
    gen_one(200000, "long");
    gen_one(200000, "zhua");
    gen_one(200000, "bin");
    gen_one(200000, "mix");
}