#include <bits/stdc++.h>

using namespace std;

int main() {
    static char spj[1 << 20];
    FILE *fs = fopen("spj_template.cpp", "r");
    int len = fread(spj, 1, 1 << 20, fs);
    fclose(fs);

    for (int T = 100; T <= 104; T ++) {
        FILE *fi = fopen((to_string(T) + ".in").c_str(), "w");
        fprintf(fi, "AGC047E\n");
        fclose(fi);

        FILE *fo = fopen((to_string(T) + ".txt").c_str(), "r");
        FILE *fa = fopen((to_string(T) + ".ans").c_str(), "w");
        fwrite(spj, 1, len, fa);
        fprintf(fa, "void init_test_data() {\n");
        fprintf(fa, "    ss << \"");
        for (int x, y; fscanf(fo, "%d%d", &x, &y) == 2; fprintf(fa, "%d %d\\n", x, y));
        fprintf(fa, "\";\n");
        fprintf(fa, "}\n");
        fclose(fo), fclose(fa);
    }
    return 0;
}