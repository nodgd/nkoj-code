#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x00002a);
int pid;
char fn[1000];

void gen(int L) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    for (int k = 1; k <= 2; k ++) {
        int len = L - (Rand() % 5);
        if (pid == 7 || pid == 10) len = L;
        for (int i = len; i >= 1; i --) {
            int b = i % 3 == 1 ? 2 : 3;
            int x = Rand() % b;
            while (i == len && x == 0) {
                x = Rand() % b;
            }
            if (pid == 7 || pid == 10) x = b - 1;
            fprintf(f, "%d", x);
        }
        fprintf(f, "\n");
    }
    fclose(f);
}

int main() {
    gen(20);
    gen(20);
    gen(20);
    gen(200);
    gen(200);
    gen(200);
    gen(200);
    gen(20000);
    gen(20000);
    gen(20000);
    return 0;
}