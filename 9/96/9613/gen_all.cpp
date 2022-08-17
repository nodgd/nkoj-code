#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9613);
int pid;
char fn[100];

int N, M, P;

int main() {
    set<pair<int,int>> s;
    for (pid = 1; pid <= 20; pid ++) {
        if (pid <= 10) {
            do {
                N = 1, M = 1, P = 2;
                for (; Rand() % 6; N = N << 1 | Rand() & 1);
                for (; Rand() % 8; M = M << 1 | Rand() & 1);
                for (; Rand() % 30; P = P << 1 | Rand() & 1);
            } while (N > 50 || M > 200 || P > 1e9 || s.count(make_pair(N, M)));
        } else {
            N = 50, M = 200;
            do {
                for (; Rand() % 2; N --);
                for (; Rand() % 2; M --);
            } while (s.count(make_pair(N, M)));
            if (pid <= 12) {
                P = Rand() % 40 + 10;
            } else {
                P = 1e9;
                P = Rand() % (P - 1) + 2;
            }
        }
        s.insert(make_pair(N, M));
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d %d\n", N, M, P);
        fclose(f);
    }
    return 0;
}