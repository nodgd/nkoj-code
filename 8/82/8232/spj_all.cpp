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
    for (int T = 1; T <= 100; T ++) {
        sprintf(fn, "data/forget%d.out", T);
        FILE *fi = fopen(fn, "r");
        if (!fi) continue;
        int ans;
        fscanf(fi, "%d", &ans);
        fclose(fi);

        sprintf(fn, "data/forget%d.ans", T);
        FILE *fo = fopen(fn, "w");
        fprintf(fo, "#ifndef ANS_VALUE_\n");
        fprintf(fo, "#define ANS_VALUE_\n");
        fprintf(fo, "int Ans = %d;\n", ans);
        fprintf(fo, "#endif\n");
        fprintf(fo, "\n");
        fwrite(spj, 1, len, fo);
        fclose(fo);
    }
    return 0;
}