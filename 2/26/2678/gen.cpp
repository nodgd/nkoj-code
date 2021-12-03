#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 Rand(time(0));
    for (int i = 1; i <= 20; i ++) {
        static char fn[100];
        sprintf(fn, "%d.in", i);
        FILE *f = fopen(fn, "w");
        int n = Rand() % 1000000000 + 1;
        if (i <= 10) n = i;
        fprintf(f, "%d\n", n);
        fclose(f);

        sprintf(fn, "cp spj_nkoj.cpp %d.out", i);
        system(fn);
    }
    return 0;
}
