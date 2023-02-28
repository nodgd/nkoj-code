#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1022a);
int sid, pid;
char fn[1000];

set<pair<int,int>> S;

void gen_one(int n, int m) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    if (pid == 1) S.clear();
    int n_, m_;
    n_ = Rand() % n + 1, m_ = m;
    if (S.count(make_pair(n_, m))) {
        m_ = Rand() % m + 1, n_ = n;
        if (sid == 4) m_ = 2;
        if (S.count(make_pair(n, m_))) {
            for (int i = 1; i <= 5; i ++) {
                n_ = Rand() % n + 1;
                m_ = Rand() % m + 1;
                if (sid == 4) m_ = 2;
                if (!S.count(make_pair(n_, m_))) break;
            }
        }
    }
    n = n_, m = m_;
    S.insert(make_pair(n, m));
    double p = Rand() % 10001 * 0.0001;
    if (sid == 1) {
        p = pid & 1 ? 0. : 1.;
    } else if (pid == 5) {
        double p_ = 1.0 - 1.0 / m * (2 + p);
        if (p_ > 0) p = p_;
    }

    fprintf(f, "%d %d %.4lf\n", n, m, p);
    fprintf(stderr, "sid=%d,pid=%d:  %d %d %.4lf\n", sid, pid, n, m, p);
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1, 1);
    gen_one(1, 1);

    sid = 2, pid = 0;
    gen_one(1, 1);
    gen_one(1, 10);
    gen_one(1, 100);
    gen_one(1, 1000);
    gen_one(1, 2000);

    sid = 3, pid = 0;
    gen_one(1, 1);
    gen_one(10, 1);
    gen_one(100, 1);
    gen_one(1000, 1);
    gen_one(2000, 1);

    sid = 4, pid = 0;
    gen_one(1, 2);
    gen_one(10, 2);
    gen_one(100, 2);
    gen_one(1000, 2);
    gen_one(2000, 2);
    gen_one(2000, 2);

    sid = 5, pid = 0;
    gen_one(100, 100);
    gen_one(100, 100);
    gen_one(100, 100);
    gen_one(100, 100);
    gen_one(100, 100);
    gen_one(100, 100);

    sid = 6, pid = 0;
    gen_one(2000, 2000);
    gen_one(2000, 2000);
    gen_one(2000, 2000);
    gen_one(2000, 2000);
    gen_one(2000, 2000);
    gen_one(2000, 2000);

}
