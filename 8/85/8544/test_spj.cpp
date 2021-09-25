#include <bits/stdc++.h>

using namespace std;

char fn[100];

int main() {
    system("g++ spj_nkoj.cpp -o spj_nkoj.exe -O2");
    for (int i = 0; i < 10; i ++) {
        for (int j = 0; j < 100; j ++) {
            sprintf(fn, "data/%d-%02d.in", i, j);
            FILE *f = fopen(fn, "r");
            if (!f) continue;
            fclose(f);

            sprintf(fn, "cp data/%d-%02d.in input.txt", i, j);
            system(fn);
            sprintf(fn, "cp data/%d-%02d.out output.txt", i, j);
            system(fn);

            int t = clock();
            system("spj_nkoj.exe");
            t = clock() - t;
            printf("%d-%02d    clock=%d\n", i, j, t);
        }
    }
    return 0;
}