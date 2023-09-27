#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x107A);
int pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

void gen_one(string fp, int N, int M) {
    sprintf(fn, "%s.in", fp.c_str());
    FILE *f = fopen(fn, "w");

    static int a[MAX_N], b[MAX_N], c[MAX_N];
    for (int i = 1; i <= M; i ++) c[i] = 0;
    int cmx = 
        fp.back() == '3' ? 5 :
        fp.back() == '4' ? 2 :
        fp.back() == '5' ? 1 :
        0;
    for (int i = 1; i <= N; i ++) {
        do {
            a[i] = Rand() % M + 1;
        } while (c[a[i]] >= cmx);
        do {
            b[i] = Rand() % M + 1;
        } while (a[i] == b[i] || c[b[i]] >= cmx);
        c[a[i]] ++, c[b[i]] ++;
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i], b[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < %s.in > %s.ans", fp.c_str(), fp.c_str());
    system(fn);
}



int main() {
    gen_one("marketplace3", 2000, 1000);
    gen_one("marketplace4", 2000, 2000);
    gen_one("marketplace5", 2000, 4399);


}