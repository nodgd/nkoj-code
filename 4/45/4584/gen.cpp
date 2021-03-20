#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    int n[] = {0, 
        3, 8, 15, 150, 180,
        200, 1000, 1300, 1600, 2000
    };
    for (int T = 1; T <= 10; T ++) {
        int N = n[T];
        int B = rand() % (200 - 10) + 10;
        int A = rand() % (B - 1) + 1;
        char buf[50];
        sprintf(buf, "data/data%d.in", T);
        FILE *f = fopen(buf, "w");
        fprintf(f, "%d\n%d %d\n", N, A, B);
        fclose(f);
    }
    return 0;
}