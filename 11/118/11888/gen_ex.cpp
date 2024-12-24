#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11888);
int sid, pid;
char fn[1000];

void gen_one(int N) {
    sprintf(fn, "data/hack%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    fprintf(fin, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        if (Rand() % 30 == 0) {
            for (; j > 1; j --) {
                if (Rand() % 3 == 0) break;
            }
        }
        fprintf(fin, "%d %d\n", j, i);
    }
    for (int k = 1; k <= 2; k ++) {
        for (int i = 1; i <= N; i ++) {
            char c = '?';
            if (Rand() % 50 == 0) c = '0' + Rand() % 2;
            fprintf(fin, "%c", c);
        }
        fprintf(fin, "\n");
    }

    fclose(fin);
    sprintf(fn, "std.exe < data/hack%d-%02d.in > data/hack%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 3, pid = 0;
    gen_one(3000);
    
    sid = 4, pid = 0;
    gen_one(5e5);
    
    sid = 5, pid = 0;
    gen_one(5e5);
    return 0;
}