#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x00002a);
char fn[1000];

int main() {
    for (int pid = 1; pid <= 20; pid ++) {
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        int H = 100, A, B, C, D;
        A = Rand() % (H + 1);
        B = Rand() % (H + 1);
        C = Rand() % (H + 1);
        D = Rand() % (H + 1);
        if (pid <= 2) {
            B = C = D = A;
        } else if (pid <= 6) {
            B = C = A;
        } else if (pid <= 10) {
            B = A, D = C;
        } else if (pid <= 14) {
            C = A;
        }
        fprintf(f, "%d %d %d %d\n", A, B, C, D);
        fclose(f);
    }
    return 0;
}