#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    [&] () {
        int x = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 0; i < 1e9; i += rand());
    } ();

    int T = 0;
    sscanf(argv[1], "%d", &T);
    int CV = T < 4 ? 10000 : 1000000;
    int cv = T < 4 ? 200 : 1000000;
    int N = 200;
    int V = CV - rand() % (CV / 10);
    int VV = 0;
    double wv = 0.523;
    sscanf(argv[2], "%lf", &wv);
    string fn = "data/data" + to_string(T) + ".in";
    FILE* f = fopen(fn.c_str(), "w");
    fprintf(f, "%d %d\n", N, V);
    for (int i = 1; i <= N; i ++) {
        int w = rand() % 200 + 1;
        int v = w * wv + rand() % w * 0.123;
        v = v < 1 ? 1 : v;
        v = v > cv ? cv : v;
        fprintf(f, "%d %d\n", v, w);
        VV += v;
    }
    printf("V = %d, VV = %d\n", V, VV);
    return 0;
}
