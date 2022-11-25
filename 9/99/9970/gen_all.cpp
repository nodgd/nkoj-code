#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9970);
int pid;
char fn[100];

const int MAX_N = 300000 + 5;

int N, P, a[MAX_N];

bool is_prime(int x)  {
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
void gen(int N_, string ty) {
    N = N_;
    do {
        P = Rand();
    } while (P < 1e9 || P > 1.1e9 || !is_prime(P));
    
    int A = ty == "100" ? 100 : 300;
    set<int> sa;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        if (ty == "18" && i > 18) {
            a[i] = a[Rand() % 18 + 1];
        } else if (ty == "unique") {
            while (sa.count(a[i])) {
                a[i] = Rand() % A + 1;
            }
            sa.insert(a[i]);
        }
    }

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, P);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}

int main() {
    gen(1, "");
    gen(18, "");
    gen(100, "18");
    gen(100, "unique");
    gen(3e5, "100");
    gen(1e4, "");
    gen(3e5, "");
    return 0;
}