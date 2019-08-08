#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <algorithm>

using namespace std;

const int MAX_N = 50000 + 5;

int ra[MAX_N], rb[MAX_N], rc[MAX_N];

int rand32() {
    return rand() << 15 | rand();
}

int main(int argc, char** argv) {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());

    int T;
    sscanf(argv[1], "%d", &T);
    int C = T < 5 ? 500 : 50000;
    int N = C- rand() % (C / 20);
    if (T >= 6) {
        N -= C / 5 * (9 - T);
    }
    C = T >= 3 && T < 6 ? 1000 : 1000000000;
    int CC = sqrt(C);

    int P = rand32() % (N / 10);
    int Q = rand32() % C + 1;
    long long mt = 0;
    for (int i = 1; i <= N; i ++) {
        int a = rand32() % C + 1;
        int b = rand32() % C + 1;
        int c = rand32() % CC + 1;
        long long t;
        if (T >= 3 && T < 6) {
            do {
                a = rand32() % C + 1;
                b = rand32() % C + 1;
                c = rand32() % CC+ 1;
                t = 1ll * ((a - 1) / c + 1) * b;
            } while (t > 500);
        }
        ra[i] = a;
        rb[i] = b;
        rc[i] = c;
        t = 1ll * ((a - 1) / c + 1) * b;
        mt = mt < t ? t : mt;
    }
    printf("mt = %lld\n", mt);


    static char buf[100];
    sprintf(buf, "data/data%d.in", T);
    FILE* f = fopen(buf, "w");
    fprintf(f, "%d %d %d\n", N, P, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d %d\n", ra[i], rb[i], rc[i]);
    }
    fclose(f);
    sprintf(buf, "my-1.exe < data/data%d.in > data/data%d.ans", T, T);
    system(buf);
    return 0;
}