#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1078a);
int sid, pid;
char fn[1000];

void gen_one(int n) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    static set<int> sn;
    while (sn.count(n)) {
        int m = n - Rand() % (n / 3);
        if (!sn.count(m)) n = m;
    }
    sn.insert(n);
    fprintf(f, "%d\n", n);
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    for (int n = 1; n <= 12; n ++) gen_one(n);
    
    sid = 2, pid = 0;
    for (int n = 13; n <= 30; n ++) gen_one(n);

    sid = 3, pid = 0;
    for (int n = 31; n <= 40; n ++) gen_one(n);
    gen_one(100);
    gen_one(100);
    gen_one(100);
    gen_one(1000);
    gen_one(1000);
    gen_one(1000);
    gen_one(100000);
    gen_one(100000);
    gen_one(100000);
    gen_one(1000000);
    gen_one(1000000);
    gen_one(1000000);
    return 0;
}