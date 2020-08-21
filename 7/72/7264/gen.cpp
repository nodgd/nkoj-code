#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    double RR[] = {
        1e2, 1e3, 1e5, 1e6, 1e6,
        1e9, 1e9, 1e9, 1e9, 1e9,
    };
    for (int T = 0; T < 10; T ++) {
        int R = RR[T];
        int r = R - (rand() << 15 | rand()) % (R / 10);
        int l = (rand() << 15 | rand()) % r + 1;
        if (T >= 5) {
            int n = T <= 7 ? 1e6 : 5e6;
            l = r - n + (rand() << 15 | rand()) % (n / 10);
        }
        static char fn[1000];
        sprintf(fn, "data/data%d.in", T + 1);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d\n", l, r);
        fclose(f);
        sprintf(fn, "my-1.exe < data/data%d.in > data/data%d.out", T + 1, T + 1);
        system(fn);
    }
    return 0;
}