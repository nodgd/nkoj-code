#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11811);
int pid;
char fn[1000];

void gen_one(int N, int M, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    





    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(5000, 10000);

    return 0;
}