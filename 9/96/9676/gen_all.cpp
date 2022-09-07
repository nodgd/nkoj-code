#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x9676);
int pid;
char fn[100];

set<pair<int,int>> nm;

void gen(int n) {
    int N, M;
    do {
        N = n, M = n;
        if (n == 4) (Rand() & 1 ? N : M) --;
        if (n > 4) (Rand() & 1 ? N : M) -= Rand() % (n / 10) + 1;
    } while (nm.count(make_pair(N, M)));
    nm.insert(make_pair(N, M));
    nm.insert(make_pair(M, N));
    
    int x = Rand() % N + 1;
    int y = Rand() % M + 1;
    int a = Rand() % (N * M) + 1;

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d %d %d %d\n", N, M, x, y, a);
    fclose(f);
    sprintf(fn, "cp spj_nkoj.cpp data/%d.out", pid);
    system(fn);
}

int main() {
    gen(2);
    gen(3);
    gen(4);
    gen(20), gen(20);
    gen(100), gen(100), gen(100);
    gen(300), gen(300);
    return 0;
}