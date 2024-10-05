#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11650);
int pid;
char fn[1000];

const int MAX_N = 300 + 5;

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static pair<int,int> a[MAX_N];
    int b[MAX_N];

    for (int i = 1; i <= N; i ++) b[i] = i;
    if (Ty == 1) {
        shuffle(b + 1, b + 1 + N, Rand);
    } else if (Ty == 2) {
        reverse(b + 1, b + 1 + N);
        int bn = 20, bs = N / bn;
        for (int i = 1; i < bn; i ++) {
            int l = i * bs - bs + 1;
            int r = i * bs + bs;
            l = max(l, 1), r = min(r, N);
            shuffle(b + l, b + r + 1, Rand);
        }
    } else if (Ty == 3) {
        reverse(b + 1, b + 1 + N);
        for (int k = 1; k <= 10; k ++) {
            for (int i = 1; i < N; i ++) {
                if (Rand() & 1) {
                    swap(b[i], b[i + 1]);
                }
            }
        }
    }
    
    for (int i = 1; i <= N; i ++) {
        a[i] = make_pair(i, b[i]);
    }
    shuffle(a + 1, a + 1 + N, Rand);

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i].first, a[i].second);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100, 1);
    gen_one(100, 2);
    gen_one(300, 1);
    gen_one(300, 2);
    gen_one(300, 3);
}