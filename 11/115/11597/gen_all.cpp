#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11597);
int pid;
char fn[1000];

const int cnt_tree[30] = {0,1,0,0,0,0,0,1,1,3,6,15,29,67,139,310,667,1480,3244,7241,16104,36192,};
int sc[30];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    printf("pid=%d, N=%d\n", pid, N);
    fclose(f);
    sprintf(fn, "cp spj_nkoj.cpp data/%d.out", pid);
    system(fn);
}

int main() {
    for (int n = 1; n <= 21; n ++) {
        sc[n] = sc[n - 1] + n * cnt_tree[n];
        printf("n=%d, c=%d, sc=%d\n", n, cnt_tree[n], sc[n]);
    }

    set<int> sn;
    for (int n = 1; n <= 30; n ++) {
        sn.insert(n);
        gen_one(n);
    }
    for (int i = 1; i <= 15; i ++) {
        int n, N;
        do {
            n = 0;
            for (int j = 1; j <= 4; j ++) {
                n = max(n, (int)(20 - Rand() % 10));
            }
            N = sc[n] - 8 + Rand() % 17;
        } while (sn.count(N));
        gen_one(N);
    }
    for (int i = 5; i >= 1; i --) {
        int N;
        do {
            N = 1e6;
            if (i > 1) N -= Rand() % (N / 10);
        } while (sn.count(N));
        gen_one(N);
    }
    return 0;
}