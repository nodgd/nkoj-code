#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11096);
int sid, pid;
char fn[1000];

typedef long long i64;
set<pair<i64,i64>> ds;

void gen_write(i64 l, i64 r) {
    if (ds.count(make_pair(l, r))) return;
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%lld %lld\n", l, r);
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_sub1() {
    for (int l = 1; l <= 7; l ++) {
        for (int r = l; r <= 7; r ++) {
            gen_write(l, r);
        }
    }
}
void gen_rand(i64 N, int C) {
    for (int i = 1; i <= C; i ++) {
        i64 l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
        } while (ds.count(make_pair(l, r)));
        gen_write(l, r);
    }
}
void gen_good(i64 N, int C) {
    for (int i = 1; i <= C; i ++) {
        i64 l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
        } while (ds.count(make_pair(l, r)) || (r ^ l) > max(l / 4, 8ll));
        gen_write(l, r);
    }
}
void gen_sub4() {
    for (int i = 1; i <= 5; i ++) {
        i64 N = 1ll << i * 12, l, r;
        N = min(N, (i64)1e18);
        do {
            l = 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
        } while (ds.count(make_pair(l, r)));
        gen_write(l, r);
    }
}


int main() {
    sid = 1, pid = 0;
    gen_sub1();
    gen_rand(20, 6);
    gen_good(20, 6);

    sid = 2, pid = 0;
    gen_rand(100, 2);
    gen_good(100, 3);

    sid = 3, pid = 0;
    gen_rand(1e4, 2);
    gen_good(1e4, 3);

    sid = 4, pid = 0;
    gen_sub4();
    
    sid = 5, pid = 0;
    gen_rand(1e6, 2);
    gen_good(1e6, 3);

    sid = 6, pid = 0;
    gen_rand(1e9, 2);
    gen_good(1e9, 3);

    sid = 7, pid = 0;
    gen_rand(1e18, 6);
    gen_good(1e18, 9);
    return 0;
}