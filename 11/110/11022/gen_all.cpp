#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11021);
int pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    fprintf(f, "%d\n", N);
    int a = Rand() % 1000 + 1;
    int b = Rand() % 1000 + 1;
    int c = Rand() % 1000 + 1;
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % (a + b + c);
        char c = x < a ? '0' : x < a + b ? '1' : '?';
        fprintf(f, "%c", c);
    }
    fprintf(f, "\n");
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(10000);
    gen_one(30000);
    gen_one(100000);
    gen_one(100000);
    return 0;
}