#include <bits/stdc++.h>

using namespace std;

char fn[100], spj[1 << 20];
int len;

int main() {
    if (1) {
        FILE *fs = fopen("spj_template.cpp", "r");
        len = fread(spj, 1, 1 << 20, fs);
        fclose(fs);
    }
    for (int p = 1; p <= 5; p ++) {
        for (char q = 'a'; q <= 'z'; q ++) {
            sprintf(fn, "data/data.%d%c.out", p, q);
            FILE *fi = fopen(fn, "r");
            if (!fi) continue;
            long long x, y, l, ans = 0;
            while (fscanf(fi, "%lld%lld%lld", &x, &y, &l) == 3) {
                ans = max(ans, l);
            }
            fclose(fi);

            sprintf(fn, "data/data.%d%c.ans", p, q);
            FILE *fo = fopen(fn, "w");
            fprintf(fo, "#ifndef ANS_VALUE_\n");
            fprintf(fo, "#define ANS_VALUE_\n");
            fprintf(fo, "long long Ans = %lld;\n", ans);
            fprintf(fo, "#endif\n");
            fprintf(fo, "\n");
            fwrite(spj, 1, len, fo);
            fclose(fo);
        }
    }
    return 0;
}