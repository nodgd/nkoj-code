#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    FILE* f = fopen("datax.in", "w");
    int N = 100;
    int M = 50000;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = rand() % 100 + 1;
        int b = rand() % 100 + 1;
        int c = rand() % 100 + 1;
        fprintf(f, "%d %d %d\n", a, b, c);
    }
    fclose(f);
    system("my-0.exe < datax.in > my-0.out");
    system("my-1.exe < datax.in > my-1.out");
    system("fc my-0.out my-1.out");
    return 0;
}