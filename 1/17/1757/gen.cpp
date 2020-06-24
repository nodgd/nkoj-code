#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    if (x <= 1) {
        return false;
    }
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    srand(time(0));
    for (int T = 1; T <= 50; T ++) {
        int M = T <= 10 ? 1e3 : T <= 20 ? 1e6 : 1e8;
        int p = 1;
        while (!is_prime(p)) {
            p = (rand() << 15 | rand()) % (M / 2) + M / 2 + 1;
        }
        int n = 
            T <= 10 ? T + 4 : 
            T <= 20 ? T - 10 + 4 : 
            T <= 30 ? T - 20 + 4 : 
            (rand() << 15 | rand()) % (p - 1) + 1;
        printf("%d %d\n", n, p);
        
        char fn[100];
        sprintf(fn, "data/data%d.in", T);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d\n", n, p);
        fclose(f);
    }
    return 0;
}