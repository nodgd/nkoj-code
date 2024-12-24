#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11908);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    if (Ty == "") Ty = to_string(Rand() % 5 * 10 + Rand() % 5 + 11);

    int K;
    static int p[MAX_N], f1[MAX_N], f2[MAX_N], d[MAX_N];

    auto tree = [&] (int f[], char ty) -> int {
        for (int i = 1; i <= N; i ++) p[i] = i, f[i] = 0;
        shuffle(p + 1, p + 1 + N, Rand);
        int md = 0;
        for (int i = 2, j; i <= N; i ++) {
            if (ty == '1') {
                j = i - 1;
            } else if (ty == '2') {
                j = i >> 1;
            } else if (ty == '3') {
                j = i - 1 - Rand() % 10;
                j = max(j, 1);
            } else if (ty == '4') {
                j = Rand() % 100 ? i - 1 : 1;
            } else if (ty == '5') {
                j = Rand() % 3 == 0 ? 1 : i - 1;
            }
            md = max(md, d[j] = d[i] + 1);
            f[p[i]] = p[j];
        }
        return md;
    };
    
    if (Ty == "bad") {
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 1; i <= N; i ++) f1[p[i]] = i == 1 ? 0 : p[i - 1];
        for (int i = 1; i <= N; i ++) f2[p[i]] = i == 1 ? 0 : p[1];
        K = 0;
    } else {
        if (Rand() % 2) swap(Ty[0], Ty[1]);
        int m1 = tree(f1, Ty[0]);
        int m2 = tree(f2, Ty[1]);
        if (m1 > m2) swap(m1, m2);
        if (sid == 3) m1 = min(m1, 1);
        if (sid == 4) m1 = min(m1, 21);
        K = N - 1;
        int rd = 3;
        if (sid == 5 && pid % 5 == 0) rd = 30;
        for (int i = 1; i <= rd; i ++) {
            int k = Rand() % m1;
            K = min(K, k);
        }
    }

    assert(0 <= K && K < N);
    fprintf(f, "%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", f1[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", f2[i], i < N ? ' ' : '\n');
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(100, "11");
    gen_one(100, "12");
    gen_one(100, "13");
    gen_one(100, "14");
    gen_one(100, "15");
    gen_one(100, "22");
    gen_one(100, "23");
    gen_one(100, "24");
    gen_one(100, "25");
    gen_one(100, "33");
    gen_one(100, "34");
    gen_one(100, "35");
    gen_one(100, "44");
    gen_one(100, "45");
    gen_one(100, "55");
    gen_one(1, "bad");

    sid = 2, pid = 0;
    gen_one(3e3, "13");
    gen_one(3e3, "25");
    gen_one(3e3, "35");
    gen_one(3e3, "45");

    sid = 3, pid = 0;
    gen_one(2e5, "12");
    gen_one(2e5, "24");

    sid = 4, pid = 0;
    gen_one(2e5, "11");
    gen_one(2e5, "44");
    gen_one(2e5, "55");

    sid = 5, pid = 0;
    gen_one(2e5, "14");
    gen_one(2e5, "15");
    gen_one(2e5, "22");
    gen_one(2e5, "23");
    gen_one(2e5, "33");
    gen_one(2e5, "34");
    gen_one(2e5, "bad");
    return 0;
}