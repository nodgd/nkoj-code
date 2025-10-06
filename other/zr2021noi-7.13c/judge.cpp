#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    assert(argc == 3);
    FILE *fo = fopen(argv[1], "r");
    FILE *fa = fopen(argv[2], "r");
    double o, a;
    for (int i = 1; fscanf(fa, "%lf", &a) == 1; i ++) {
        fscanf(fo, "%lf", &o);
        double e = abs(o - a) / a;
        printf("%.10lf\n", e);
    }
    return 0;
}