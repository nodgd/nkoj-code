#include <cstdio>
#include <ctime>
#include <cstdlib>

using namespace std;

int main() {
    {
        int t = 0;
        FILE* f = fopen("gen.in", "r");
        if (f != NULL) {
            fscanf(f, "%d", &t);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", t + 1);
        fclose(f);
        srand(t);
    }
    int N = 8;
    int M = rand() % (N / 2) + 1;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", rand() & 1, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = rand() % (i - 1) + 1;
        printf("%d %d\n", j, i);
    }
    return 0;
}