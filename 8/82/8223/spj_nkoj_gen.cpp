#include <bits/stdc++.h>

using namespace std;

int main() {
    static char spj[1 << 20];
    FILE *fs = fopen("spj_template.cpp", "r");
    int spj_len = fread(spj, 1, 1 << 20, fs);
    fclose(fs);
    for (int p = 1; p <= 4; p ++) {
        for (int q = 1; q <= 100; q ++) {
            static char fn[1000], buf[1000];
            sprintf(fn, "data/data%d-%d.out", p, q);
            FILE *fi = fopen(fn, "r");
            if (fi == NULL) continue;
            sprintf(fn, "data/data%d-%d.ans", p, q);
            FILE *fo = fopen(fn, "w");
            fprintf(fo, "#ifndef ANS_TABLE_\n");
            fprintf(fo, "#define ANS_TABLE_\n");
            fprintf(fo, "char ans[10][1000] = {\n");
            fprintf(fo, "    \"\",\n");
            while (fscanf(fi, "%[^\n]\n", buf) == 1) {
                fprintf(fo, "    \"%s\",\n", buf);
            }
            fprintf(fo, "};\n");
            fprintf(fo, "#endif\n\n");
            fwrite(spj, 1, spj_len, fo);
            fclose(fi), fclose(fo);
        }
    }
    return 0;
}