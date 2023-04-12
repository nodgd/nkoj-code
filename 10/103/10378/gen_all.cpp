#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10378);
int pid;
char fn[1000];

void gen_one(int T, int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", T);
    set<pair<int,int>> s;
    for (int i = 1; i <= T; i ++) {
        int n, m;
        do {
            n = Rand() % N + 1;
            m = Rand() % min((n >> 1) + 1, M + 1);
            if (Rand() % 1000 == 0) {
                m = Rand() % min(n + 1, M + 1);
            }
        } while (s.count(make_pair(n, m)));
        fprintf(f, "%d %d\n", n, m);
        s.insert(make_pair(n, m));
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(0, 2e5, 2e5);
    gen_one(10, 8, 8);
    gen_one(2e5, 2e5, 0);
    gen_one(2e5, 5000, 5000);
    gen_one(10, 2e5, 2e5);
    gen_one(2e5, 2e5, 2e5);
    return 0;
}