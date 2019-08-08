#include <cstdio>
#include <cstdlib>
#include <ctime>

using namespace std;

long long rand64() {
    long long x = 0;
    for (int i = 1; i <= 10; i ++) {
        x = x << 15 | rand();
    }
    return x & 0x7fffffffffffffff;
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());

    for (int T = 0; T < 10; T ++) {
        char op[] = "udlr";
        int OP = T < 2 ? 1 : T < 4 ? 2 : 4;
        int N = T == 4 ? 8 : T == 5 ? 10 : T == 10 ? 5 : 60 - rand() % 10;
        long long M = rand64() % (1ll << N);
        int Q = T < 10 ? 10000 : 6;
        char buf[100];
        sprintf(buf, "data/data%d.in", T);
        FILE* f = fopen(buf, "w");


        fprintf(f, "%d %lld %d\n", N, M, Q);
        long long R = 1, C = 1;
        for (int i = 1; i <= N; i ++) {
            int j = rand() % OP;
            fprintf(f, "%c", op[j]);
            if (op[j] == 'u' || op[j] == 'd') {
                R <<= 1;
            } else {
                C <<= 1;
            }
        }
        fprintf(f, "\n");
        for (int i = 1; i <= Q; i ++) {
            long long x = rand64() % R;
            long long y = rand64() % C;
            fprintf(f, "%lld %lld\n", x, y);
        }
        fclose(f);


        sprintf(buf, "my-1.exe < data/data%d.in > data/data%d.ans", T, T);
        system(buf);
    }
    return 0;
}