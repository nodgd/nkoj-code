#include <bits/stdc++.h>

using namespace std;

char buf[1 << 20], spj[1 << 20];

int main() {
    FILE *fspj = fopen("spj_template.cpp", "r");
    int spj_len = fread(spj, 1, 1 << 20, fspj);
    fclose(fspj);

    for (int r = 1; r <= 20; r ++) {
        sprintf(buf, "data/matrix%d.ans", r);
        FILE *fans = fopen(buf, "r");
        sprintf(buf, "data/matrix%d.out", r);
        FILE *fout = fopen(buf, "w");

        fprintf(fout, "#ifndef ANS_TABLE_\n");
        fprintf(fout, "#define ANS_TABLE_ 1\n");
        fprintf(fout, "const char qans[][5] = {\n");
        fprintf(fout, "    \"\",\n");
        while (fscanf(fans, "%[^\n]\n", buf) == 1) {
            if (buf[0] == 'Y' || buf[0] == 'N') {
                fprintf(fout, "    \"%s\",\n", buf);
            }
        }
        fprintf(fout, "};\n");
        fprintf(fout, "#endif\n");
        fprintf(fout, "\n\n");
        fwrite(spj, 1, spj_len, fout);

        fclose(fout);
        fclose(fans);
    }
    return 0;
}