#include <bits/stdc++.h>

using namespace std;

int main() {
    int N = 1000000000;
    int S = 1000000;
    int P = 1000000007;
    int fac = 1;
    printf("int fac_table[] = { 1,");
    for (int i = 1; i <= N; i ++) {
        fac = 1ll * fac * i % P;
        if (i % S == 0) {
            printf("%d,", fac);
        }
    }
    printf("};\n");
    return 0;
}