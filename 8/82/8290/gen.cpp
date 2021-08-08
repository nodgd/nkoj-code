#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int P1 = 0;
void gen_one(i64 N_) {
    static char s[100], fn[100];
    for (int i = 0; i < 16; i ++) s[i] = '0' + rand() % 2;
    random_shuffle(s, s + 16);
    i64 N = 0;
    for (int i = 1; i <= 4; i ++) N = N << 15 | rand();
    N %= N_;
    if (N_ == 1ll << 30) N = N_;
    sprintf(fn, "data/data%d.in", ++ P1);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%s\n%lld\n", s, N);
    fclose(f);
}
int main() {
    srand(12345);
    gen_one(10 + 1);
    gen_one(1000 + 1);
    gen_one(1000000 + 1);
    gen_one(1000000 + 1);
    gen_one(1ll << 30);
    gen_one(1ll << 30);
    gen_one(1ll << 30);
    gen_one(1ll << 60);
    gen_one(1ll << 60);
    gen_one(1ll << 60);
    return 0;
}