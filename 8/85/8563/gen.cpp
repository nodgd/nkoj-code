#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    static char fn[100];
    static long long a[10000 + 5];
    for (int I = 1; I <= 5; I ++) {
        int N = pow(10, I - 1);

        for (int i = 1; i <= N; i ++) {
            if (i <= 5 || rand() % 100 == 0) {
                do {
                    a[i] = 0;
                    for (int j = 0; j < 4; j ++) {
                        a[i] = a[i] << 15 | rand();
                    }
                } while (a[i] > 1e16);
            } else {
                int j;
                do {
                    j = (rand() << 15 | rand()) % (i - 1) + 1;
                } while (a[j] > 1e17);
                a[i] = a[j] * 10 + rand() % 10;
            }
        }
        random_shuffle(a + 1, a + 1 + N);

        sprintf(fn, "%d.in", I);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%lld\n", a[i]);
        }
        fclose(f);

        sprintf(fn, "my-1.exe < %d.in > %d.out", I, I);
        system(fn);
    }
    return 0;
}