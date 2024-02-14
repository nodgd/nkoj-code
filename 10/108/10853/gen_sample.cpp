#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x1082d);
int sid, pid;
char fn[10000];

void gen_one(int N, int M) {
    if (!sid) sprintf(fn, "mst%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int K = 3e5 / N;
    int A = 1e9;
    fprintf(f, "%d %d %d\n", N, K, M);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < K; j ++) {
            int a = Rand() % (A * 2 + 1) - A;
            fprintf(f, "%d%c", a, j + 1 < K ? ' ' : '\n');
        }
    }
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = Rand() % N;
            y = Rand() % N;
        } while (x == y || es.count(make_pair(x, y)));
        fprintf(f, "%d %d\n", x, y);
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
    }

    fclose(f);
    sprintf(fn, "std.exe < mst%d.in > mst%d.ans", pid, pid);
    system(fn);
}

int main() {
    sid = 0, pid = 2;
    gen_one(500, 500 * 499 / 2);
    gen_one(1e3, 3e5);
    gen_one(1.5e5, 0);
    gen_one(1.5e5, 1.5e5);
    return 0;
}