#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

int rand32() {
    return rand() << 15 | rand();
}

int main() {
    for (int T = 0; T < 10; T ++) {
        srand(123 * T + 45678);
        int N = T < 3 ? 200 : T < 6 ? 2000 : 200000;
        int M = N;
        int A = 1000000;
        char buf[100];
        sprintf(buf, "data/data%d.in", T);
        FILE* f = fopen(buf, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int a = rand32() % A + 1;
            fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
        }
        fprintf(f, "%d\n", M);
        for (int i = 1; i <= M; i ++) {
            int l = rand32() % N + 1;
            int r = rand32() % N + 1;
            if (l > r) {
                swap(l, r);
            }
            fprintf(f, "%d %d\n", l, r);
        }
        fclose(f);
        sprintf(buf, "my-1.exe < data/data%d.in > data/data%d.ans", T, T);
        system(buf);
    }
    return 0;
}