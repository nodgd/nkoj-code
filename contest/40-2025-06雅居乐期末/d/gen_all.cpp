#include <bits/stdc++.h>

using namespace std;

const int f[][2] = {
    {1, 7},
    {1, 20},
    {40, 14},
    {20, 19},

    {1000, 4},
    {1000, 29},
    {1000, 45},
    {1000, 60},

    {1000, 987},
    {1000, 1000},
};

char fn[1000];

int main() {
    for (int pid = 0; pid < 10; pid ++) {
        sprintf(fn, "data/d%d.in", pid);
        FILE *fin = fopen(fn, "w");
        fprintf(fin, "%d %d\n", f[pid][0], f[pid][1]);
        fclose(fin);
        sprintf(fn, "my-1.exe < data/d%d.in > data/d%d.out", pid, pid);
        system(fn);
    }
    return 0;
}