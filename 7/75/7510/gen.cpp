#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    set<int> sn;
    for (int T = 1; T <= 20; T ++) {
        static char buf[100];
        sprintf(buf, "data/data%d.in", T);
        int N = T <= 2 ? 10 :
                T <= 4 ? 15 : 
                T <= 6 ? 30 :
                T <= 10 ? 100 :
                T <= 16 ? 1000 :
                4000;
        int n, p;
        do {
            n = N - rand() % (N / 10 + 1);
        } while (sn.count(n));
        sn.insert(n);
        do {
            p = 1e9;
            p -= (rand() << 15 | rand()) % (p / 10);
        } while (!is_prime(p));
        FILE *f = fopen(buf, "w");
        fprintf(f, "%d %d\n", n, p);
        fclose(f);
    }
    return 0;
}