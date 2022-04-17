#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x7214);
int pid;
char fn[100];

int Q, X;

void gen_sample() {
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int x1, x2, y1, y2;
        x1 = Rand() % X + 1;
        x2 = Rand() % X + 1;
        y1 = Rand() % X + 1;
        y2 = Rand() % X + 1;
        if (x1 > x2) swap(x1, x2);
        if (y1 > y2) swap(y1, y2);
        fprintf(f, "%d %d %d %d\n", x1, y1, x2, y2);
    }
    fclose(f);
}

int main() {
    Q = 300, X = 300;
    gen_sample();
    Q = 100000, X = 1e9;
    gen_sample();
    return 0;
}