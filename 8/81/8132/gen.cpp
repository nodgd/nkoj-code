#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

set<i64> sn;

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}
void gen1(int k, int p, int &q) {
    if (sn.count(k)) return;
    q ++;
    char fn[100];
    sprintf(fn, "data/data%d-%02d.in", p, q);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", k);
    fclose(f);
}
void gen2(int K, int p, int &q) {
    for (int i = 1; i <= 5; i ++) {
        int k = K;
        if (i > 1) k -= (rand() << 15 | rand()) % (K / 10);
        gen1(k, p, q);
    }
}
void gen3(int K, int p, int &q) {
    for (int i = 1; i <= 5; i ++) {
        int k = (rand() << 15 | rand()) % K + 1;
        gen1(k, p, q);
    }
}
void gen4(int K, int p, int &q) {
    for (int i = 1, k; i <= 5; i ++) {
        do {
            k = (rand() << 15 | rand()) % K + 1;
        } while (!is_prime(k));
        gen1(k, p, q);
    }
}
void gen5(int K, int p, int &q) {
    const int t[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
    for (int i = 1, k; i <= 5; i ++) {
        k = 1;
        for (int j = 1; j <= 10; j ++) {
            int x = t[rand() % 10];
            if (1ll * k * x <= K) k *= x;
        }
        gen1(k, p, q);
    }
}

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());
    
    //子任务1
    int p = 1, q = 0;
    for (int k = 1; k <= 10; k ++) {
        gen1(k, p, q);
    }
    printf("p=%d, q=%d\n", p, q);

    //子任务2
    p = 2, q = 0;
    for (int k = 11; k <= 25; k ++) gen1(k, p, q);
    gen2(1e3, p, q);
    gen3(1e3, p, q);
    gen4(1e3, p, q);
    gen5(1e3, p, q);
    gen1(720, p, q);
    gen1(729, p, q);
    gen1(484, p, q);
    gen1(512, p, q);
    gen1(968, p, q);
    printf("p=%d, q=%d\n", p, q);

    //子任务3
    p = 3, q = 0;
    gen2(1e6, p, q);
    gen3(1e6, p, q);
    gen4(1e6, p, q);
    gen5(1e6, p, q);
    gen1(720720, p, q);
    gen1(540540, p, q);
    gen1(540225, p, q);
    gen1(994009, p, q);
    gen1(992016, p, q);
    printf("p=%d, q=%d\n", p, q);
    
    //子任务4
    p = 4, q = 0;
    gen2(1e9, p, q);
    gen3(1e9, p, q);
    gen4(1e9, p, q);
    gen5(1e9, p, q);
    gen1(999999999, p, q);
    gen1(507912192, p, q);
    gen1(56205009, p, q);
    gen1(39916800, p, q);
    gen1(998244352, p, q);
    printf("p=%d, q=%d\n", p, q);

    return 0;
}
