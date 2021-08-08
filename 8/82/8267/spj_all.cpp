#include <bits/stdc++.h>

using namespace std;

char fn[100], spj[1 << 20], ans[10 << 20];
int len;

int main() {
    if (1) {
        FILE *fs = fopen("spj_template.cpp", "r");
        len = fread(spj, 1, 1 << 20, fs);
        fclose(fs);
    }
    for (int p = 1; p <= 7; p ++) {
        for (int q = 1; q <= 9; q ++) {
            sprintf(fn, "data/data%d-%d.out", p, q);
            FILE *fi = fopen(fn, "r");
            if (!fi) continue;
            fscanf(fi, "%[^\n]\n", ans);
            fclose(fi);
            
            sprintf(fn, "data/data%d-%d.ans", p, q);
            FILE *fo = fopen(fn, "w");
            fwrite(spj, 1, len, fo);
            fprintf(fo, "void init_fans() {\n");
            fprintf(fo, "    fans << \"%s\";\n", ans);
            fprintf(fo, "}\n");
            fprintf(fo, "\n");
            fclose(fo);

            memset(ans, 0, sizeof(0));
        }
    }
    return 0;
}