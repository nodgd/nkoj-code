#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10425);
int pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

char a[MAX_N];

void gen_one(int N, char Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 5;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int n = N;
        if (tid > 1) n -= Rand() % (n / 10);
        for (int i = 0; i < n; i ++) {
            a[i] = '0' + Rand() % 2;
            if (Ty == 'A') {
                a[i] = '0';
            } else if (Ty == 'B') {
                a[i] = '0' + (i & 1);
            }
        }
        a[n] = 0;
        fprintf(f, "%s\n", a);
    }
    fclose(f);
    sprintf(fn, "std2.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(50);
    gen_one(300);
    gen_one(2000);
    gen_one(1e5, 'A');
    gen_one(1e5, 'B');
    gen_one(1e5);
    return 0;
}