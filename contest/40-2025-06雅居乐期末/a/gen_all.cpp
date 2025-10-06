#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x4000a);
char fn[1000], s[1000];
int pid;

void gen_one(int N, int L) {
    sprintf(fn, "data/a%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    fprintf(fin, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int l = Rand() % L + 1;
        int k = Rand() % (l + 1);
        for (int j = 0; j < l; j ++) {
            s[j] = Rand() % 26 + 'A';
            if (Rand() & 1) s[j] += 32;
        }
        s[l] = 0;
        fprintf(fin, "%s %d\n", s, k);
    }
    fclose(fin);
    sprintf(fn, "my-1.exe < data/a%d.in > data/a%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(4, 4);
    gen_one(10, 10);
    gen_one(40, 40);
    gen_one(100, 100);
    return 0;
}