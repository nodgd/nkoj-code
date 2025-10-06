#include <bits/stdc++.h>

using namespace std;

char fn[1000];

int main() {
    for (int pid = 1; pid <= 25; pid ++) {
        sprintf(fn, "data/%d.in", pid);
        FILE *fin = fopen(fn, "w");
        fprintf(fin, "%d\n", pid);
        fclose(fin);
        sprintf(fn, "cp spj_nkoj.cpp data/%d.out", pid);
        system(fn);
    }
    return 0;
}