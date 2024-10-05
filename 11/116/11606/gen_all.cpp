#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11606);
int pid;
char fn[1000];

void gen_one(long long K, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    if (Ty) K -= Rand() % (K / 20);
    fprintf(f, "%lld\n", K);
    fclose(f);
    sprintf(fn, "cp spj_nkoj.cpp data/%d.out", pid);
    system(fn);
}

int main() {
    for (int i = 1; i <= 10; i ++) gen_one(i);
    for (int i = 1; i <= 3; i ++) gen_one(Rand() % (long long)(1e16) + 1);
    for (int i = 1; i <= 3; i ++) gen_one((long long)(1e16), 1);
    gen_one(9007199254740992ll);
    gen_one(5559060566555523ll);
    gen_one(8086598962041600ll);
    gen_one(9882774340543152ll);
    return 0;
}