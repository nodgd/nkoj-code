#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10133);
char fn[1000], buf[1000];

int main() {
    for (int i = 1; i <= 20; ) {
        int x = i <= 10 ? i : i - 10;
        char y = 'a' + Rand() % 26;
        sprintf(fn, "pod_tests/pod%d%c.out", x, y);
        FILE *f = fopen(fn, "r");
        if (!f) continue;
        fscanf(f, "%s", buf);
        fclose(f);
        int res = strcmp(buf, "NIE") != 0;
        if (res ^ (i <= 10)) continue;
        printf("i=%d, fn=%s, buf=%s\n", i, fn, buf);

        sprintf(fn, "cp pod_tests/pod%d%c.in data/%d.in", x, y, i);
        system(fn);
        if (!res) {
            sprintf(fn, "cp pod_tests/pod%d%c.out data/%d.out", x, y, i);
        } else {
            sprintf(fn, "cp spj_nkoj.cpp data/%d.ans", i);
        }
        system(fn);
        i ++;
    }
    return 0;
}