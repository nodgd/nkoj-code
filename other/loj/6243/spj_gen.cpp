#include <bits/stdc++.h>

using namespace std;

int main() {
    static char spj[1 << 20], fn[100];
    FILE *fs = fopen("spj_nkoj.cpp", "r");
    int spj_len = fread(spj, 1, 1 << 20, fs);
    fclose(fs);

    for (int i = 0; i <= 100; i ++) {
        for (int j = 0; j <= 100; j ++) {
            sprintf(fn, "data/light.%d-%d.out", i, j);
            FILE *fo = fopen(fn, "r");
            if (!fo) continue;
            int ans = 0;
            fscanf(fo, "%d", &ans);
            fclose(fo);
            printf("fn=%s, ans=%d\n", fn, ans);

            sprintf(fn, "data/light.%d-%d.ans", i, j);
            FILE *fa = fopen(fn, "w");
            fprintf(fa, "int ans = %d;\n", ans);
            fwrite(spj, 1, spj_len, fa);
            fclose(fa);
        }
    }
    return 0;
}