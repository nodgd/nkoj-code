#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10551);
int pid;
char fn[10000];

const int MAX_N = 200000 + 5;

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static char a[MAX_N];
    long long sum = 0, num = 0;
    if (Ty == 2) {
        for (int i = 1; i <= N * 2 + 1; i ++) a[i] = '1';
        if (Rand() % 2) {
            int j = Rand() % (N << 1 | 1) + 1;
            a[j] = '0';
            sum += j, num += 1;
        }
    } else {
        for (int i = 1; i <= N * 2 + 1; i ++) {
            a[i] = '0' + Rand() % 2;
            if (a[i] == '0') {
                sum += i, num ++;
            }
        }
        while (num <= 1 || (sum % (2 * N + 2) == 0) != Ty) {
            int j = Rand() % (N << 1 | 1);
            if (a[j] == '1') {
                num ++, sum += j, a[j] = '0';
            } else {
                num --, sum -= j, a[j] = '1';
            }
        }
    }

    fprintf(f, "%d\n", N);
    a[N * 2 + 2] = 0;
    fprintf(f, "%s", a + 1);
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(3, 0);
    gen_one(1, 1);
    gen_one(2, 1);
    gen_one(3, 1);
    gen_one(1, 2);
    gen_one(3, 2);
    gen_one(5, 2);
    gen_one(10, 0);
    gen_one(10, 1);
    gen_one(10, 2);
    gen_one(100, 0);
    gen_one(100, 1);
    gen_one(100, 2);
    gen_one(100000, 0);
    gen_one(100000, 1);
    gen_one(100000, 2);
}