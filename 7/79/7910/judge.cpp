#include <bits/stdc++.h>

using namespace std;

int main() {
    char buf[100];
    double a, b;
    for (int T = 1; T <= 80; T ++) {
        a = -1, b = -2;
        sprintf(buf, "my-1.exe < old_data/data%02d.in > my-1.out", T);
        system(buf);
        FILE *f = fopen("my-1.out", "r");
        fscanf(f, "%lf", &a);
        fclose(f);
        sprintf(buf, "old_data/data%02d.out", T);
        f = fopen(buf, "r");
        fscanf(f, "%lf", &b);
        fclose(f);
        printf("T=%d a-b=%.10lf\n", T, a - b);
    }
    return 0;
}