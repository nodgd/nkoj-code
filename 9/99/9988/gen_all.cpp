#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x99a);
int sid, pid;
char fn[1000];


void gen(int n) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", n);
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    for (int n = 1; n <= 5; n ++) gen(n);

    sid = 2, pid = 0;
    gen(6), gen(7), gen(13), gen(18), gen(19), gen(20);

    sid = 3, pid = 0;
    gen(30), gen(49), gen(84), gen(151), gen(172), gen(199), gen(200);

    sid = 4, pid = 0;
    gen(233), gen(666), gen(999), gen(2333), gen(3998), gen(3999), gen(4000);
    
    return 0;
}