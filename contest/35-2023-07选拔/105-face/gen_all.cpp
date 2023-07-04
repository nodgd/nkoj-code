#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(202307105);
int pid;
char fn[10000];

char a[1000 + 5];

void gen_one(string T) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N = 1000;
    int M = 1000;
    if (pid != 103 && pid % 2) {
        (Rand() & 1 ? N : M) -= Rand() % 20;
    }
    if (pid == 101) N = 3, M = 10;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int k = Rand() % T.size();
            a[j] = T[k];
        }
        a[M + 1] = 0;
        fprintf(f, "%s\n", a + 1);
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(":()");

    gen_one(":()-");
    gen_one(":()-");

    gen_one(":()-<>D;i");
    gen_one(":()-<>D;i");
    gen_one(":()-<>D;i");

    gen_one(":()-<>D;i=");
    gen_one(":()-<>D;i=");
    gen_one(":()-<>D;i=");
    gen_one(":()-<>D;i=");

    pid = 100;
    gen_one(":()-<>D;i=");
    gen_one(":()-");
    gen_one(":()-<>D;i=");

    return 0;
}