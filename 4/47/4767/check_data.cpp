#include <cstdio>

using namespace std;

int main() {
    char buf[100];
    int min_x = 0u >> 1, max_x = -1;
    for (int T = 1; T <= 12; T ++) {
        sprintf(buf, "TestData/TestData%03d.in", T);
        FILE* f = fopen(buf, "r");
        int N, M, x;
        fscanf(f, "%d%d", &N, &M);
        for (int i = 1; i <= N + M - 2; i ++) {
            fscanf(f, "%d", &x);
            min_x = min_x > x ? x : min_x;
            max_x = max_x < x ? x : max_x;
        }
        fclose(f);
    }
    printf("%d %d\n", min_x, max_x);
    return 0;
}