#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x111a);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

int N, Ans, a[MAX_N], b[MAX_N];
long long A, B;

void gen_one(int N_, string Ty) {
    sprintf(fn, "data/permutation%d.in", ++ pid);
    if (Ty[0] == 'A') return;
    FILE *f = fopen(fn, "w");

    N = N_;
    if (Ty[0] == 'C' || Ty[0] == 'D') N -= Rand() % 11;
    for (int i = 1; i <= N; i ++) a[i] = b[i] = i;
    
    auto check = [] () -> int {
        static pair<int,int> p[MAX_N];
        static int c[MAX_N];
        for (int i = 1; i <= N; i ++) {
            p[i] = make_pair(a[i], b[i]);
            c[i] = 0;
        }
        sort(p + 1, p + 1 + N);
        long long CP = 0, CN = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = p[i].second; j >= 1; j -= j & -j) CP += c[j];
            for (int j = p[i].second; j <= N; j += j & -j) c[j] ++;
        }
        CN = N * (N - 1ll) / 2 - CP;
        if ((A + B + CN) % 2) return 0;
        if (CN > A + B) return 0;
        if (A + B > 2 * CP + CN) return 0;
        if (abs(A - B) > CN) return 0;
        return 1;
    };

    while (1) {
        shuffle(a + 1, a + 1 + N, Rand);
        shuffle(b + 1, b + 1 + N, Rand);
        long long t = N * (N - 1ll) >> 1;
        A = Rand() % (t + 1);
        B = Rand() % (t + 1);
        Ans = check();
        if (Ans ^ (pid == 7)) break;
    }

    fprintf(f, "%d %lld %lld\n", N, A, B);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "data/permutation%d.ans", pid);
    f = fopen(fn, "w");
    fprintf(f, "%d\n", Ans);
    fclose(f);
}

int main() {
    gen_one(10, "-");
    gen_one(10, "-");

    gen_one(5000, "AB");
    gen_one(5000, "AB");
    gen_one(5000, "A");
    gen_one(5000, "A");

    gen_one(5000, "C");
    gen_one(5000, "C");
    gen_one(200000, "D");
    gen_one(200000, "D");
}