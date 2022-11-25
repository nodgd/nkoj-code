#include <bits/stdc++.h>

using namespace std;

int sid, pid;
char fn[1000];

void gen(int n) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", n);
    fclose(f);
    
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    f = fopen(fn, "w");
    fprintf(f, "%d\n", n);
    fclose(f);

}

int main() {
    sid = 1, pid = 0;
    for (int n = 1; n <= 8; n ++) {
        gen(n);
    }

    sid = 2, pid = 0;
    gen(20);
    gen(32);
    gen(35);
    gen(36);
    gen(37);
    gen(50);

    sid = 3, pid = 0;
    gen(1023);
    gen(1024);
    gen(1032);
    gen(1033);
    gen(1034);
    gen(2000);

    sid = 4, pid = 0;
    gen(65536);
    gen(65536 + 14);
    gen(65536 + 15);
    gen(65536 + 16);
    gen(123456);
    gen(262144 - 1);
    gen(262144);
    gen(262144 + 16);
    gen(262144 + 17);
    gen(262144 + 18);
    gen(262144 + 19);
    gen(400000);
    return 0;
}