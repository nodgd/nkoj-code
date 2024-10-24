#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11735);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int T) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N = 1e9;
    static set<pair<int,int>> ds;
    fprintf(f, "%d\n", T);
    int tid = 1;
    for (int m = 2; m <= 50; m ++) {
        for (int n = 1; n < m; n ++) {
            fprintf(f, "%d %d\n", n, m);
            ds.insert(make_pair(n, m));
            tid ++;
        }
    }
    for (; tid <= T; tid ++) {
        int n, m;
        do {
            n = Rand() % N + 1;
            m = Rand() % N + 1;
        } while (n >= m || ds.count(make_pair(n, m)));
        fprintf(f, "%d %d\n", n, m);
        ds.insert(make_pair(n, m));
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e5);
    return 0;
}