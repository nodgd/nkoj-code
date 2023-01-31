#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1782f);
int pid;
char fn[100];

void gen_one(int n, int q) {
    if (n == -1) {
        n = Rand() % 500 + 1;
    }
    if (q == -1) {
        q = Rand() % 10001;
    }
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", n, q);
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 0);
    gen_one(1, 1);
    gen_one(1, 1e4);
    gen_one(1, -1);
    
    gen_one(2, -1);
    gen_one(3, -1);
    gen_one(4, -1);
    gen_one(5, -1);
    
    gen_one(11, -1);
    gen_one(67, -1);
    gen_one(128, -1);
    gen_one(233, -1);
    
    gen_one(-1, -1);
    gen_one(-1, -1);
    gen_one(-1, -1);
    gen_one(-1, -1);
    
    gen_one(500, -1);
    gen_one(500, -1);
    gen_one(500, -1);
    gen_one(500, -1);
    
    return 0;
}
