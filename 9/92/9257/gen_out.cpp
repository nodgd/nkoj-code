#include <bits/stdc++.h>

using namespace std;

char spj[1 << 20];
int spj_len;
char fn[100];

int main() {
    FILE *f = fopen("spj_nkoj.cpp", "r");
    spj_len = fread(spj, 1, 1 << 20, f);
    fclose(f);

    for (int p = 1; p <= 3; p ++) {
        for (char q = 'a'; q <= 'z'; q ++) {
            sprintf(fn, "data/%d%c.out", p, q);
            f = fopen(fn, "r");
            if (!f) continue;
            int ans = 0;
            fscanf(f, "%d", &ans);
            fclose(f);
            printf("fn='%s', ans=%d\n", fn, ans);
            sprintf(fn, "data/%d%c.ans", p, q);
            f = fopen(fn, "w");
            fprintf(f, "#ifndef ANS_\n");
            fprintf(f, "#define ANS_\n");
            fprintf(f, "int Ans = %d;\n", ans);
            fprintf(f, "#endif\n");
            fwrite(spj, 1, spj_len, f);
            fclose(f);
        }
    }
    return 0;
}