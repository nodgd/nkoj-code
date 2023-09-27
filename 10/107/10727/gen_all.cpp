#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10727);

int main() {
    FILE *f = fopen("1.in", "w");
    int T = 50;
    int N = 99999;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int L, R;
        if (tid % 5 == 1) {
            do {
                L = Rand() % N + 1;
                R = Rand() % N + 1;
            } while (L >= R);
        } else if (tid % 5 == 2) {
            do {
                for (R = 0; Rand() % 10; R <<= 1) {
                    R |= Rand() & 1;
                }
            } while (R < 1 || R >= N);
            do {
                L = Rand() % N + 1;
            } while (L + R > N);
            R += L;
        } else if (tid % 5 == 3 || tid % 5 == 4) {
            do {
                L = 10000 - Rand() % 2000;
                R = 10000 + Rand() % 2000;
            } while (L >= R);
        } else {
            do {
                L = Rand() % 99 + 1;
                R = Rand() % 99 + 1;
            } while (L >= R);
            if (tid > 10) {
                int d = Rand() % (N - R + 1);
                L += d, R += d;
            }
        }
        fprintf(f, "%d %d\n", L, R);
    }
    fclose(f);
    system("std2.exe < 1.in > 1.out");
    return 0;
}