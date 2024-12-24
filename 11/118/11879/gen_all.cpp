#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11878);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int A = 1e9;
    static int a[MAX_N], b[MAX_N];

    if (Ty == "rand") {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % A + 1;
            b[i] = Rand() % A + 1;
        }
    } else if (Ty == "bad") {
        int D = A / 2 / N;
        a[1] = A / 2 + Rand() % D + 1;
        b[1] = A / 2 - Rand() % D - 1;
        for (int i = 2; i <= N; i ++) {
            do {
                a[i] = A / 2 + D * (i - 1) + Rand() % D + 1;
                b[i] = A / 2 - D * (i - 1) - Rand() % D - 1;
            } while (i % 2 ^ a[i] - a[1] > b[1] - b[i]);
        }
    } else if (Ty == "good") {
        A /= 2;
        for (int i = 1; i <= N; i ++) {
            a[i] = A + Rand() % A + 1;
            b[i] = A - Rand() % A - 1;
        }
        for (int k = 1; k <= 200; k ++) {
            int* ab = k & 1 ? a : b;
            vector<int> p, v;
            for (int i = 1; i <= N; i ++) {
                if (Rand() % 5 == 0) {
                    p.push_back(i);
                    v.push_back(ab[i]);
                }
            }
            sort(v.begin(), v.end());
            for (int i = 0; i < p.size(); i ++) {
                ab[p[i]] = v[i];
            }
        }
        reverse(b + 1, b + 1 + N);
    }

    for (int i = 1; i <= N; i ++) {
        if (Rand() % 2) swap(a[i], b[i]);
    }
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, "rand");
    gen_one(10, "rand");
    gen_one(3e3, "rand");
    gen_one(3e3, "bad");
    gen_one(1e5, "rand");
    gen_one(1e5, "bad");
    gen_one(1e5, "good");
    gen_one(5e5, "rand");
    gen_one(5e5, "bad");
    gen_one(5e5, "good");
    return 0;
}