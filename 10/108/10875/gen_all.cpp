#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10875);
int pid;
char fn[10000];

void gen_one(int T, int N_, int M_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", T);
    static set<pair<int,int>> ds;
    for (int i = 1; i <= T; i ++) {
        int n, m;
        do {
            n = Rand() % N_ + 1;
            m = Rand() % M_ + 1;
        } while (ds.count(make_pair(n, m)));
        ds.insert(make_pair(n, m));
        fprintf(f, "%d %d\n", n, m);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(8, 8, 8);
    gen_one(1e3, 1e3, 1e3);
    gen_one(5e4, 5e4, 5e4);
    gen_one(1e5, 1e9, 1);
    gen_one(1e5, 1e9, 1e9);
    return 0;
}