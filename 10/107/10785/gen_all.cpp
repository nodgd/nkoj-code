#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x1078b);
int sid, pid;
char fn[1000];

typedef long long i64;

void gen_one(int L, long long K) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    assert(1 <= K && K <= 1e15);
    fprintf(f, "%lld %d\n", K, L);
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(10000, 1);
    gen_one(10000, 2);
    gen_one(10000, 3);
    gen_one(10000, 4);
    gen_one(10000, 5);
    gen_one(10000, 6);
    gen_one(10000, 7);
    gen_one(10000, 8);
    gen_one(10000, 666);
    gen_one(10000, 999);
    gen_one(10000, 2333);
    gen_one(10000, 4399);
    gen_one(10000, 4998);
    gen_one(10000, 4999);
    gen_one(10000, 5000);


    sid = 2, pid = 0;
    auto Cn3 = [] (int x) {
        return x * (x - 1ll) * (x - 2ll) / 6;
    };
    gen_one(10000, Cn3(3));
    gen_one(10000, Cn3(4));
    gen_one(10000, Cn3(5));
    gen_one(10000, Cn3(100));
    gen_one(10000, Cn3(777));
    gen_one(10000, Cn3(1000));
    int k2 = 2000;
    for (; Cn3(k2) > 1e9; k2 --);
    gen_one(10000, k2 - 2);
    gen_one(10000, k2 - 1);
    gen_one(10000, k2 - 0);


    sid = 3, pid = 0;
    gen_one(10000, 123456);
    gen_one(10000, 114514);
    gen_one(10000, 998244);
    gen_one(10000, 919810);
    gen_one(10000, 999999);
    gen_one(10000, 1000000);


    sid = 4, pid = 0;
    i64 km = 1e9;
    gen_one(10000, km - Rand() % (int)(km * 0.9));
    gen_one(10000, km - Rand() % (int)(km * 0.9));
    gen_one(10000, km - Rand() % (int)(km * 0.3));
    gen_one(10000, km - Rand() % (int)(km * 0.3));
    gen_one(10000, km - Rand() % (int)(km * 0.01));
    gen_one(10000, km - Rand() % (int)(km * 0.01));


    sid = 5, pid = 0;
    gen_one(1000, 1ll << 30);
    gen_one(1000, 1ll << 31);
    gen_one(1000, 1ll << 32);
    gen_one(1000, 1ll << 40);
    gen_one(1000, 1ll << 41);
    gen_one(1000, 1ll << 47);
    gen_one(1000, 1ll << 48);
    gen_one(1000, 1ll << 49);


    sid = 6, pid = 0;
    km = 1e15;
    gen_one(1000, km - Rand() % (int)(km * 0.9));
    gen_one(1000, km - Rand() % (int)(km * 0.9));
    gen_one(1000, km - Rand() % (int)(km * 0.3));
    gen_one(1000, km - Rand() % (int)(km * 0.3));
    gen_one(1000, km - Rand() % (int)(km * 0.01));
    gen_one(1000, km - Rand() % (int)(km * 0.01));


    return 0;
}
