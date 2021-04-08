#include <bits/stdc++.h>

using namespace std;

char spj[1 << 20];
int len;

void gen_one(FILE *fi, FILE *fo) {
    static char buf[100];
    int Q = 0;
    for (; fscanf(fi, "%s", buf) != -1; Q ++);
    fseek(fi, 0, SEEK_SET);

    fprintf(fo, "#ifndef ANS_TABLE_\n");
    fprintf(fo, "#define ANS_TABLE_\n");
    fprintf(fo, "const int Q = %d;\n", Q);
    fprintf(fo, "const double ans[300005] = {\n");
    for (int i = 0; i < Q; i ++) {
        fscanf(fi, "%s", buf);
        if (buf[0] == 'N') {
            fprintf(fo, "2e20,\n");
        } else {
            fprintf(fo, "%s,\n", buf);
        }
    }
    fprintf(fo, "};\n");
    fprintf(fo, "#endif\n\n");
    fflush(fo);
    fwrite(spj, 1, len, fo);
}

int main() {
    FILE *fspj = fopen("spj_nkoj.cpp", "r");
    len = fread(spj, 1, 1 << 20, fspj);
    fclose(fspj);
    static char fn0[100], fn1[100];
    for (int p = 1; p <= 10; p ++) {
        for (int q = 1; q <= 10; q ++) {
            sprintf(fn0, "data/out/template%d_%d.out", p, q);
            sprintf(fn1, "data/template%d_%d.ans", p, q);
            FILE *fi = fopen(fn0, "r");
            if (fi != NULL) {
                printf("%s\n", fn0);
                FILE *fo = fopen(fn1, "w");
                gen_one(fi, fo);
                fclose(fo);
            }
            fclose(fi);
        }
    }
    return 0;
}