#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;

char fn[100];


int main() {
    map<u64,int> H;
    for (int pid = 1; pid <= 153; pid ++) {
        sprintf(fn, "data/TestData%03d.in", pid);
        FILE *f = fopen(fn, "r");
        u64 h = 0;
        for (int x; fscanf(f, "%d", &x) == 1; h = h * 19260817 ^ x);
        fclose(f);

        if (!H.count(h)) {
            H[h] = pid;
        } else {
            printf("check data %d and %d\n", H[h], pid);
            while (1) {
                scanf("%s", fn);
                if (fn[0] == 'y') {
                    sprintf(fn, "rm data/TestData%03d.in", pid);
                    system(fn);
                    sprintf(fn, "rm data/TestData%03d.out", pid);
                    system(fn);
                    break;
                } else if (fn[0] == 'n') {
                    break;
                }
            }
        }
    }
    return 0;
}