#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(12581);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 250000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int T = 250000 / N;
    static i64 a[MAX_N];
    i64 A = 1e18;
    long double R = 5;
    R = (sqrt(R) + 1) / 2;
    
    auto check = [] (i64 x, i64 y) -> void {
        printf("check(%lld,%lld)=", x, y);
        i64 k = 0, t;
        while (y) t = x % y, x = y, y = t, k ++;
        printf("%lld\n", k);
    };

    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        set<i64> sa;
        if (Ty == "good") {
            a[1] = A - A / 100 - Rand() % (A / 3) + 1;
            a[2] = a[1] / R;
            if (pid == 2 && tid <= 90000 ||
                pid == 4 && tid <= 300 ||
                pid == 6 && tid <= 1) {
                a[1] = 1 + (tid - 1) / 300;
                a[2] = 1 + (tid - 1) % 300;
                while (a[1] + a[2] <= A) {
                    swap(a[1], a[2]), a[1] += a[2];
                }
            }
            check(a[1], a[2]);
            sa.insert(a[1]);
            sa.insert(a[2]);
            for (int i = 3; i <= N; i ++) {
                do a[i] = A - Rand() % (A / 100);
                while (sa.count(a[i]));
                sa.insert(a[i]);
            }
        } else {
            for (int i = 1; i <= N; i ++) {
                do a[i] = Rand() % A + 1;
                while (sa.count(a[i]));
                sa.insert(a[i]);
            }
        }
        sort(a + 1, a + 1 + N);
        fprintf(fin, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            assert(a[i - 1] < a[i]);
            fprintf(fin, "%lld%c", a[i], i < N ? ' ' : '\n');
        }
    }

    fclose(fin); 
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2, "rand");
    gen_one(2, "good");
    gen_one(500, "rand");
    gen_one(500, "good");
    gen_one(250000, "rand");
    gen_one(250000, "good");
    return 0;
}