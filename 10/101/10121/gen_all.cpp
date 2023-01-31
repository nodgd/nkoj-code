#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1782 * 'G');
int pid;
char fn[100];

const int MAX_N = 200000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    static int cnt[MAX_N];
    int T = 200000 / N;
    T = min(T, 10000);
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            cnt[i] = 0;
        }
        for (int i = 2, p; i <= N; i ++) {
            do {
                p = Rand() % (i - 1) + 1;
            } while (cnt[p] == 2);
            fprintf(f, "%d%c", p, i < N ? ' ' : '\n');
            cnt[p] ++;
        }
    }
    fclose(f);
    sprintf(fn, "copy data\\%d.in input.txt", pid);
    system(fn);
    sprintf(fn, "copy spj_nkoj.cpp data\\%d.ans", pid);
    system(fn);
    sprintf(fn, "std.exe < input.txt > output.txt", pid);
    system(fn);
    system("spj_nkoj.exe");
}

int main() {
    gen_one(5);
    gen_one(8);
    gen_one(10);
    gen_one(15);
    gen_one(20);
    
    gen_one(1000);
    gen_one(10000);
    gen_one(100000);
    gen_one(200000);
    gen_one(200000);

    return 0;
}
