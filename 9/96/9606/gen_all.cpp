#include <bits/stdc++.h>

using namespace std;

const int n[100] = {
    0,
    1, 2, 3, 4, 5,
    10, 11, 15, 16, 17,
    50, 70, 100, 200, 300,
    1000, 2000, 3000, 5000, 7000,
};
char fn[100];

int main() {
    mt19937 Rand(0x96aa);
    for (int pid = 1; pid <= 20; pid ++) {
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", n[pid]);
        fclose(f);
        sprintf(fn, "cp spj_nkoj.cpp data/%d.out", pid);
        system(fn);
    }
    return 0;
}