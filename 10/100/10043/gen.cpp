#include <bits/stdc++.h>

using namespace std;

int sid, pid;
char fn[1000];
mt19937_64 Rand(10043);

typedef long long i64;

const int MAX_N = 5000 + 5;

i64 N, M;
map<i64,i64> a;

void gen_one(i64 N_, i64 M_) {
    N = N_, M = M_;
    if ((~pid & 1) && N > 100) {
        N -= Rand() % (N / 20);
    }
    a.clear();
    int sc = 0;
    for (int i = 1; i <= M; i ++) {
        i64 p, c;
        do {
            p = Rand() % N + 1;
        } while (a.count(p));
        c = Rand() % 2;
        if (i == M) c = sc % 2;
        a[p] = c;
    }
    
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%lld %lld\n", N, M);
    for (auto t: a) {
        fprintf(f, "%lld %lld\n", t.first, t.second);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(16, 0);
    gen_one(16, 4);
    gen_one(16, 16);

    sid = 2, pid = 0;
    gen_one(1e6, 0);
    gen_one(1e6, 5000);

    sid = 3, pid = 0;
    gen_one(1e9, 0);
    gen_one(1e18, 0);
    gen_one(1e18, 0);

    sid = 4, pid = 0;
    gen_one(1e9, 5000);
    gen_one(1e18, 5000);
    
    return 0;
}