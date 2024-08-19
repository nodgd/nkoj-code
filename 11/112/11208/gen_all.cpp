#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11207);
int sid, pid;
char fn[1000];

const int MAX_N = 1000 + 5;

void gen_one(int N, int M, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    static pair<int,int> e[MAX_N];
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);

    for (int i = 2, j; i <= N; i ++) {
        if (Ty == "rand") j = Rand() % (i - 1) + 1;
        if (Ty == "line") j = i - 1;
        if (Ty == "star") j = 1;
        if (Ty == "heap") j = i >> 1;
        e[i - 1] = make_pair(p[i], p[j]);
    }
    shuffle(e + 1, e + N, Rand);

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 0, pid = 0;
    gen_one(7, 7, "rand");
    
    sid = 1, pid = 0;
    gen_one(10, 10, "rand");

    sid = 2, pid = 0;
    gen_one(50, 50, "rand");
    gen_one(50, 50, "line");
    gen_one(50, 50, "star");
    gen_one(50, 50, "heap");

    sid = 3, pid = 0;
    gen_one(100, 100, "rand");
    gen_one(100, 100, "line");
    gen_one(100, 100, "star");
    gen_one(100, 100, "heap");

    sid = 4, pid = 0;
    gen_one(50, 1e5, "rand");
    gen_one(50, 1e5, "line");
    gen_one(50, 1e5, "star");
    gen_one(50, 1e5, "heap");

    sid = 5, pid = 0;
    gen_one(200, 1e5, "line");
    gen_one(500, 1e5, "line");
    gen_one(1000, 1e5, "line");

    sid = 6, pid = 0;
    gen_one(1000, 1e5, "rand");
    gen_one(1000, 1e5, "star");
    gen_one(1000, 1e5, "heap");

    return 0;
}