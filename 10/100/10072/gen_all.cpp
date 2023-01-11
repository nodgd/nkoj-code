#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10072);
int pid;
char fn[1000];

int N, M, Z;

int main() {
    for (pid = 1; pid <= 20; pid ++) {
        if (pid <= 2) N = 3;
        else if (pid <= 6) N = 7;
        else if (pid <= 9) N = 20;
        else if (pid <= 12) N = 18;
        else if (pid <= 16) N = 19;
        else N = 20;
        
        if (pid <= 1) M = 5;
        else if (pid <= 2) M = 1e5;
        else if (pid <= 4) M = 15;
        else if (pid <= 6) M = 1e5;
        else if (pid <= 7) M = N - 1;
        else if (pid <= 9) M = N;
        else M = 1e5;

        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        Z = Rand() % (N - 2) + 2;
        fprintf(f, "%d %d %d\n", N, M, Z);
        for (int i = 1; i <= M; i ++) {
            int x, y;
            if (i < N) {
                x = i + 1;
                y = Rand() % (x - 1) + 1;
            } else {
                do {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                } while (x == y);
            }
            fprintf(f, "%d %d\n", x, y);
        }
        fclose(f);
        sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
        system(fn);
    }
    return 0;
}