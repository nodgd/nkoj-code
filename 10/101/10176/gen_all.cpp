#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x101aa);
int pid;
char fn[1000];

void gen_one() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int Q = 60;
    int K = pid + 1;
    set<pair<int,int>> s;
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int n, k = K;
        if (Rand() & 1) {
            k = Rand() % K + 1;
        }
        do {
            int m = Rand() % 18 + 1;
            n = Rand() % (1 << m) + 1;
        } while (n < 1 || n > 1e5 || s.count(make_pair(n, k)));
        if (i == 1) n = 1e5;
        fprintf(f, "%d %d\n", n, k);
        s.insert(make_pair(n, k));
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    for (int k = 1; k <= 25; k ++) {
        gen_one();
    }
    return 0;
}