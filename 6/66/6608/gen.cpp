#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    int n[] = {
        88, 111, 222, 444, 777,
        999, 3333, 4444, 5555, 6666
    };
    for (int i = 0; i < 10; i ++) {
        static char fn[100];
        sprintf(fn, "data/data%d.in", i);
        freopen(fn, "w", stdout);
        unsigned int y = rand() << 30 | rand() << 15 | rand();
        y |= 0x80000000;
        printf("%d %u\n", n[i], y);
        fclose(stdout);
        fprintf(stderr, "%d %u\n", n[i], y);
    }
    return 0;
}