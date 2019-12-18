#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int T = 1;
    int N = 300000;
    printf("%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int n = (rand() << 15 | rand()) % N + 1;
        printf("%d\n", n);
    }
    return 0;
}