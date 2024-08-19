#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11281);
int sid, pid;
char fn[1000];

void gen_one(int M) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int n, m, k, p;
    static set<pair<int,int>> ds;
    while (1) {
        n = m = 2;
        if (pid <= 3) m = M - 3 + pid;
        for (int i = 1; i <= 3; i ++) {
            n = max(n, (int)(Rand() % (M - 1) + 2));
            m = max(m, (int)(Rand() % (M - 1) + 2));
        }
        if (n > m) swap(n, m);
        if (sid == 3 && !ds.count(make_pair(m, m))) n = m;
        if (!ds.count(make_pair(n, m))) break;
    }
    ds.insert(make_pair(n, m));

    k = pid & 1 ? 1 : 2;
    if (sid == 2) k = 1;

    auto is_prime = [] (int x) -> int {
        if (x < 2 || x > 2 && (~x & 1)) return 0;
        for (int i = 3; i * i <= x; i += 2) {
            if (x % i == 0) return 0;
        }
        return 1;
    };
    do {
        p = Rand() & INT_MAX;
    } while (p < 1e8 || p > 1.07e9 || !is_prime(p));

    fprintf(f, "%d %d %d %d\n", n, m, k, p);
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    for (; pid < 8; gen_one(20));

    sid = 2, pid = 0;
    for (; pid < 4; gen_one(100));

    sid = 3, pid = 0;
    for (; pid < 8; gen_one(30));

    sid = 4, pid = 0;
    for (; pid < 6; gen_one(30));

    sid = 5, pid = 0;
    for (; pid < 8; gen_one(40));

    sid = 6, pid = 0;
    for (; pid < 8; gen_one(70));

    sid = 7, pid = 0;
    for (; pid < 8; gen_one(100));

    return 0;
}