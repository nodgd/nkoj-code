#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11097);
int pid;
char fn[1000];

set<pair<int,int>> ds;

int main() {
    for (pid = 1; pid <= 10; pid ++) {
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");

        int T = 50, N = 10 * pid * pid;
        fprintf(f, "%d\n", T);
        for (int tid = 1; tid <= T; tid ++) {
            int n, k;
            do {
                n = k = 0;
                for (int i = 1; i <= (pid == 1 ? 1 : 4); i ++) {
                    n = max(n, (int)(Rand() % N + 1));
                }
                if (tid % (T / 5) == 0) n = N;
                k = Rand() % (n * (n + 1) / 2) + 1;
            } while (ds.count(make_pair(n, k)));
            fprintf(f, "%d %d\n", n, k);
            ds.insert(make_pair(n, k));
        }
        fclose(f);
        sprintf(fn, "cp spj_nkoj.cpp data/%d.ans", pid);
        system(fn);
    }
    return 0;
}