#include <bits/stdc++.h>

using namespace std;

int pid;
char fn[1000];

void gen_one(int N, int r, int c, int v) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    printf("%s\n", fn);

    fprintf(f, "%d\n", N);
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            int t = x == r && y == c ? v : 0;
            fprintf(f, "%d%c", t, y < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    system("g++ my-1.cpp -o my-1.exe -O2");
    system("my-1.exe < data/sample1.in > data/sample1.out");
    system("my-1.exe < data/sample2.in > data/sample2.out");
    system("my-1.exe < data/sample3.in > data/sample3.out");


    gen_one(2, 1, 1, 1);
    gen_one(4, 4, 4, 4);
    gen_one(4, 0, 0, 0);
    gen_one(5, 4, 2, 4);
    gen_one(5, 1, 5, 2);

    gen_one(8, 1, 1, 3);
    gen_one(8, 6, 8, 5);
    gen_one(8, 8, 4, 1);
    gen_one(9, 2, 2, 5);
    gen_one(9, 5, 9, 6);

    gen_one(11, 1, 6, 8);
    gen_one(11, 4, 2, 8);
    gen_one(11, 8, 10, 3);
    gen_one(11, 10, 11, 2);
    gen_one(11, 11, 10, 1);

    gen_one(13, 1, 1, 5);
    gen_one(13, 3, 9, 8);
    gen_one(13, 7, 11, 10);
    gen_one(13, 11, 7, 11);
    gen_one(13, 13, 1, 3);

    return 0;
}