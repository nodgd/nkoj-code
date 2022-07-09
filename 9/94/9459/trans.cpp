#include <bits/stdc++.h>

using namespace std;

char buf[1 << 20], fn[1 << 10];

int main() {
    for (int i = 0; i < 10; i ++) {
        for (int j = 0; j < 100; j ++) {
            sprintf(fn, "%d-%02d.in", i, j);
            FILE *f = fopen(fn, "r");
            if (!f) continue;
            fscanf(f, "%s\n", buf);
            int len = fread(buf, 1, 1 << 20, f);
            fclose(f);
            f = fopen(fn, "w");
            fwrite(buf, 1, len, f);
            fclose(f);
        }
    }
    return 0;
}