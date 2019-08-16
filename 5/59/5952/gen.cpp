#include <cstdio>
#include <cstdlib>
#include <ctime>

using namespace std;

int rand32() {
    return rand() << 15 | rand();
}

int main() {
    for (int T = 0; T < 10; T ++) {
        srand(123 * T + 45678);
        int N = T < 3 ? 200 : T < 6 ? 2000 : 200000;
        int A = 1000000;
        char buf[100];
        sprintf(buf, "data/data%d.in", T);
        FILE* f = fopen(buf, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int a = rand32() % A + 1;
            fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
        }
        fclose(f);
        sprintf(buf, "my-1.exe < data/data%d.in > data/data%d.ans", T, T);
        system(buf);
    }
    return 0;
}