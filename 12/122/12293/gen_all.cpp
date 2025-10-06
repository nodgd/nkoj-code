#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12293);
int pid;
char fn[1000];

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    fprintf(fin, "%d\n", N);
    for (int i = 2, j; i <= N; i ++) {
        if (Ty == 1) j = 1;
        else if (Ty == 2) j = i - 1;
        else if (Ty == 3) j = i >> 1;
        else if (Ty == 4) j = i - 1 - i % 2;
        else if (Ty == 5) j = i - 1 - Rand() % 5, j = max(j, 1);
        else if (Ty == 6) j = i % 88 ? i - i % 88 : i - 1;
        else if (Ty == 7) j = i % 88 ? i - i % 88 : i >> 1;
        else if (Ty == 8) j = Rand() % 10 + 1, j = min(j, i - 1);
        else if (Ty == 9) j = Rand() % 88 ? i - 1 : 1;
        else if (Ty == 10) j = Rand() % (i - 1) + 1;
        j = min(max(j, 1), i - 1);
        fprintf(fin, "%d%c", j, i < N ? ' ' : '\n');
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    int n = 8000;
    gen_one(n, 1);
    gen_one(n, 2);
    gen_one(n, 3);
    gen_one(n, 4);
    gen_one(n, 5);

    gen_one(n, 6);
    gen_one(n, 7);
    gen_one(n, 8);
    gen_one(n, 9);
    gen_one(n, 10);
    return 0;
}