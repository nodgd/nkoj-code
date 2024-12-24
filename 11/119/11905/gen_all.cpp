#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11905);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int N = N_, M = N_;
    if (sid == 1 && pid == 1) N -= Rand() % 5 + 1;
    if (sid == 1 && pid == 2) M -= Rand() % 5 + 1;
    if (sid == 4 && pid == 1) N = 1;
    if (sid == 4 && pid == 2) M = 1;

    static int t, k, r, c[MAX_N];
    t = min(N, 100000);
    if (sid == 1 && pid == 3) t = 0;
    if (sid == 1 && pid == 4) t = 1;
    r = Rand() % M + 1;
    do {
        k = Rand() % min(N, M) + 1;
    } while (N > 1 && M > 1 && k % 2 == pid % 2);

    if (sid == 4 && pid == 3) {
        c[1] = Rand() % (N - t * 2 + 1) + 1;
        for (int i = 1; i <= t; i ++) {
            c[i] = c[i - 1] + 1 + Rand() % 2;
        }
    } else {
        set<int> sc;
        for (int i = 1; i <= t; i ++) {
            do {
                c[i] = Rand() % N + 1;
            } while (sc.count(c[i]));
            sc.insert(c[i]);
        }
        sort(c + 1, c + 1 + t);
    }

    fprintf(f, "%d %d\n", M, N);
    fprintf(f, "%d %d %d\n", t, k, r);
    for (int i = 1; i <= t; i ++) {
        fprintf(f, "%d%c", c[i], i < t ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(100);
    gen_one(100);
    gen_one(100);
    gen_one(100);
    
    sid = 2, pid = 0;
    gen_one(2000);

    sid = 3, pid = 1;
    gen_one(1e5);
    
    sid = 4, pid = 0;
    gen_one(1e9);
    gen_one(1e9);
    gen_one(1e9);
    gen_one(1e9);
}