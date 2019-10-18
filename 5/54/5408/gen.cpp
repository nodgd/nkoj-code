#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    FILE* f = fopen("datax.in", "w");
    int N = 3;
    int M = 8;
    int A = 4;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = rand() % A + 1;
        int b = rand() % A + 1;
        int c = rand() % A + 1;
        if (rand() % 3) b = (A - 1) / b + 1;
        c = a + rand() % 3;
        c = c > A ? A : c;
        fprintf(f, "%d %d %d\n", a, b, c);
    }
    fclose(f);
    // system("my-0.exe < datax.in > my-0.out");
    system("my-1.exe < datax.in > my-1.out");
    system("grh.exe < datax.in > grh.out");
    system("fc grh.out my-1.out");
    return 0;
}