#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10424);
int sid, pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

int N;
void gen_one(int N_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    N = N_;
    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int fa = Rand() % (i - 1) + 1;
        fprintf(f, "%d%c", fa, i < N ? ' ' : '\n');
    }
    int H = 1e6;
    for (int i = 1; i <= N; i ++) {
        int h = Rand() % H + 1;
        fprintf(f, "%d%c", h, i < N ? ' ' : '\n');
    }
    int V = 1e6;
    for (int i = 1; i <= N; i ++) {
        int v = Rand() % V + 1;
        fprintf(f, "%d%c", v, i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(20);
    
    sid = 2, pid = 0;
    gen_one(1000);
    
    sid = 3, pid = 0;
    gen_one(1e5);
    
    return 0;
}