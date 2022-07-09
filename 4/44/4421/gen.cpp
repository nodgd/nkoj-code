#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(4421);

const int N_[] = {2000, 30000, 60000, 80000, 100000};
const int P = 998244353;
char fn[100];

int main() {
    for (int tid = 0; tid < 5; tid ++) {
        sprintf(fn, "%d.in", tid);
        FILE *f = fopen(fn, "w");
        int N = N_[tid];
        fprintf(f, "%d\n", N);
        set<int> s;
        for (int i = 1; i <= N; i ++) {
            int x, y;
            do {
                x = Rand() % P;
                y = Rand() % P;
            } while (s.count(x));
            fprintf(f, "%d %d\n", x, y);
            s.insert(x);
        }
        fclose(f);
        sprintf(fn, "my-1.exe < %d.in > %d.out", tid, tid);
        system(fn);
    }
    return 0;
}