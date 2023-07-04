#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10470);
int pid;
char fn[1000];

void gen_one(int T, int N, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", T);
    set<pair<int,int>> s;
    for (int i = 1; i <= T; i ++) {
        int n, m;
        do {
            n = Rand() % N + 1;
            m = Rand() % n + 1;
            if (Ty == 1) m = n;
        } while (n < 3 || s.count(make_pair(n, m)));
        fprintf(f, "%d %d\n", n, m);
        s.insert(make_pair(n, m));
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    pid = 1;
    gen_one(50, 50);
    gen_one(2000, 10000);
    gen_one(2000, 1e9, 1);
    gen_one(2000, 1e9);
}