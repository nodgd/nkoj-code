#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int T = 1; T <= 20; T ++) {
        static char fn[100];
        sprintf(fn, "data/data%d.in", T);
        FILE *f = fopen(fn, "wb");
        fprintf(f, "%d\n", T);
        fclose(f);
    }
    return 0;
}