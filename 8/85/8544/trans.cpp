#include <bits/stdc++.h>

using namespace std;

char spj[1 << 20];
int spj_len;
char fn[100], buf[32 << 20];

void trans(FILE *fi, FILE *fo, int h) {
    for (int i = 0; i < h; i ++) {
        fscanf(fi, "%[^\n]\n", buf);
    }
    int len = fread(buf, 1, sizeof(buf), fi);
    fwrite(buf, 1, len, fo);
}

int main() {
    if (1) {
        FILE *fs = fopen("spj_nkoj.cpp", "r");
        spj_len = fread(spj, 1, sizeof(spj), fs);
        fclose(fs);
    }
    for (int i = 0; i <= 10; i ++) {
        for (int j = 0; j <= 100; j ++) {
            sprintf(fn, "tests/%d-%02d.in", i, j);
            FILE *fi = fopen(fn, "r");
            if (!fi) continue;
            printf("fn=%s\n", fn);
            sprintf(fn, "data/%d-%02d.in", i, j);
            FILE *fo = fopen(fn, "w");
            trans(fi, fo, 1);
            fclose(fi), fclose(fo);
            
            sprintf(fn, "tests/%d-%02d.out", i, j);
            fi = fopen(fn, "r");
            sprintf(fn, "data/%d-%02d.out", i, j);
            fo = fopen(fn, "w");
            trans(fi, fo, 2);
            fclose(fi), fclose(fo);

            sprintf(fn, "data/%d-%02d.ans", i, j);
            FILE *fa = fopen(fn, "w");
            fwrite(spj, 1, spj_len, fa);
            fclose(fa);
        }
    }
    return 0;
}