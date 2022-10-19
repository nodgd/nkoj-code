#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;

mt19937 Rand(9882);
FILE *fin, *fout;
char fn[100], buf[100];
int pid, n, N;
struct Item {
    i64 a, b, c, d, e, f, ans;
    void read() {
        fscanf(fin, "%lld%lld%lld%lld%lld%lld", &a, &b, &c, &d, &e, &f);
        fscanf(fout, "%s", buf);
        ans = buf[0] == 'T';
    }
    void write() {
        fprintf(fin, "%lld %lld %lld %lld %lld %lld\n", a, b, c, d, e, f);
        fprintf(fout, ans ? "Takahashi\n" : "Aoki\n");
    }
} a[MAX_N * 30];

int main() {
    N = 0;
    for (pid = 0; pid <= 28; pid ++) {
        sprintf(fn, "old/%03d.in", pid);
        fin = fopen(fn, "r");
        sprintf(fn, "old/%03d.out", pid);
        fout = fopen(fn, "r");
        fscanf(fin, "%d\n", &n);
        for (int i = 0; i < n; i ++) {
            a[N + i].read();
        }
        fclose(fin), fclose(fout);

        shuffle(a + N, a + N + n, Rand);
        N += n;

        sprintf(fn, "data/%03d.in", pid);
        fin = fopen(fn, "w");
        sprintf(fn, "data/%03d.out", pid);
        fout = fopen(fn, "w");
        int n_ = min(n, max(100, n / 100));
        fprintf(fin, "%d\n", n_);
        for (int i = 0; i < n_; i ++) {
            a[N - 1 - i].write();
        }
        fclose(fin), fclose(fout);
        N -= n_;
    }
    
    shuffle(a, a + N, Rand);
    shuffle(a, a + N, Rand);
    sprintf(fn, "data/%03d.in", pid);
    fin = fopen(fn, "w");
    sprintf(fn, "data/%03d.out", pid);
    fout = fopen(fn, "w");
    n = 1e5, n = min(N, n);
    fprintf(fin, "%d\n", n);
    for (int i = 1; i <= n; i ++) {
        a[i].write();
    }
    fclose(fin), fclose(fout);
    return 0;
}