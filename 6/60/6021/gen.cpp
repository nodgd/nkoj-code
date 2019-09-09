#include <cstdio>
#include <cstdlib>

using namespace std;

int main() {
    {
        int s = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &s);
            fclose(f);
        }
        srand(s);
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", s + 1);
        fclose(f);
        for (int i = 1; i < 1e9; i += rand());
    }
    int N = 500000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = rand() << 15 | rand();
        j = j % (i - 1) + 1;
        printf("%d %d\n", j, i);
    }
    return 0;
}