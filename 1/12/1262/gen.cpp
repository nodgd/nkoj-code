#include <bits/stdc++.h>

using namespace std;

int main() {
    const long long N[] = {
        89, 898,
        89898, 98989,
        8989898, 9898989,
        898989898, 989898989,
        8989898989ll, 9898989898ll,
    };
    for (int i = 0; i < 10; i ++) {
        char fn[233];
        sprintf(fn, "data/data%d.in", i);
        FILE *f = fopen(fn, "wb");
        fprintf(f, "%lld\n", N[i]);
        fclose(f);
    }
    return 0;
}