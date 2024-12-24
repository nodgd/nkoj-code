#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9514);
int pid;
char fn[1000];

const int MAX_N = 5000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static pair<int,int> e[MAX_N];
    static int p[MAX_N];

    for (int i = 2, j; i <= N; i ++) {
        if (Ty == "rand") {
            j = Rand() % (i - 1) + 1;
        } else if (Ty == "line") {
            j = i - 1;
        } else if (Ty == "heap") {
            j = i >> 1;
        } else if (Ty == "zhua") {
            j = Rand() % 15 == 0 ? 1 : i - 1;
        } else if (Ty == "star") {
            j = 1;
        }
        e[i - 1] = make_pair(i, j);
    }
    shuffle(e + 1, e + N, Rand);
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    
    fprintf(f, "%d\n", N);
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
    gen_one(10, "rand");
    gen_one(10, "line");
    gen_one(10, "heap");
    gen_one(10, "star");
    gen_one(10, "zhua");

    gen_one(100, "rand");
    gen_one(100, "line");
    gen_one(100, "heap");
    gen_one(100, "star");
    gen_one(100, "zhua");

    gen_one(500, "rand");
    gen_one(500, "line");
    gen_one(500, "heap");
    gen_one(500, "star");
    gen_one(500, "zhua");

    gen_one(5000, "rand");
    gen_one(5000, "line");
    gen_one(5000, "heap");
    gen_one(5000, "star");
    gen_one(5000, "zhua");
    return 0;
}