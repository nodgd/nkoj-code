#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12544);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static int val[MAX_N], cnt[MAX_N];
    static int fath[MAX_N];
    static pair<int,int> qry[MAX_N];
    set<pair<int,int>> qs;
    for (int i = 1; i <= N; i ++) cnt[i] = 0;
    
    int Q = N, A = N;
    if (pid == 3) N -= 10;
    if (pid == 4) Q -= 10;

    auto newval = [&] () -> int {
        int x;
        do x = Rand() % A + 1; while (cnt[x]);
        return ++ cnt[x], x;
    };

    if (Ty == "hehe" || Ty == "haha") {
        assert(N == 2e5);
        val[1] = newval();
        static int v[MAX_N];
        if (Ty == "hehe") {
            for (int i = 0; i < 50000; i += 2) v[i] = v[i + 1] = newval();
        } else {
            for (int i = 0; i < 25000; i ++) v[i] = newval();
        }
        for (int i = 2; i <= N; i ++) {
            if (i <= 100000) {
                if (i == 2 || i == 50000) fath[i] = 1;
                else if (i % 3 == 2) fath[i] = i - 1 - Rand() % 3, fath[i] = max(fath[i], 1);
                else if (i % 3 == 0) fath[i] = i - 1;
                else fath[i] = i - 1 - Rand() % 2;
                if (i % 3 == 2) val[i] = newval();
                else val[i] = val[i - 1];
            } else {
                if (Ty == "hehe") {
                    if (i == 100001) fath[i] = 49999;
                    else if (i == 150001) fath[i] = 99999;
                    else if (i % 2 == 1) fath[i] = i - 1 - Rand() % 2;
                    else fath[i] = i - 1;
                    if (i == 100001 || i == 150001) shuffle(v, v + 50000, Rand);
                    if (i <= 150000) val[i] = v[i - 100001];
                    else val[i] = v[i - 150001];
                } else {
                    if (i % 2 == 0) fath[i] = i - 1;
                    else if (i <= 150000) fath[i] = max(Rand() % 49998, Rand() % 49998) + 2;
                    else fath[i] = max(Rand() % 50000, Rand() % 50000) + 50000;
                    if (i <= 150000) val[i] = v[i - 100001 >> 1];
                    else val[i] = v[i - 150001 >> 1];
                }
            }
        }
        for (int i = 1; i <= Q; i ++) {
            int &x = qry[i].first, &y = qry[i].second;
            do {
                if (i <= 30000) {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                } else if (i <= 80000) {
                    do x = 100001 + Rand() % 50000 * 2; while (x > 150000);
                    do y = 150001 + Rand() % 50000 * 2; while (y > 200000);
                } else {
                    do x = 2 + Rand() % 20000 * 3; while (x > 49999);
                    do y = 50000 + Rand() % 20000 * 3; while (y > 100000);
                }
            } while (qs.count(qry[i]));
            qs.insert(qry[i]);
        }
    } else if (Ty == "zhua") {
        assert(N == 200000);
        int n = 450;
        static int v[905];
        for (int i = 0; i < n * 2; i ++) v[i] = newval();
        for (int i = 2; i <= N; i += n) {
            shuffle(v, v + n * 2, Rand);
            for (int j = 0; j < n && i + j <= N; j ++) {
                fath[i + j] = !j ? 1 : i + j - 1;
                val[i + j] = v[j + 1];
            }
        }
        for (int i = 1; i <= Q; i ++) {
            int &x = qry[i].first, &y = qry[i].second, t;
            do {
                if (i <= 30000) {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                } else if (i <= 110000) {
                    do t = Rand() % n * n + 2; while (t > N);
                    do x = t + Rand() % n; while (x > N);
                    do y = t + Rand() % n; while (y > N);
                } else {
                    do x = Rand() % n * n + 2; while (x > N);
                    do y = Rand() % n * n + 2; while (y > N);
                }
            } while (qs.count(qry[i]));
            qs.insert(qry[i]);
        }
    } else {
        if (Ty == "high") {
            val[1] = newval();
            for (int i = 2; i <= N; i ++) {
                if (i <= N / 2) fath[i] = i - 1 - Rand() % 7, fath[i] = max(fath[i], 1);
                else fath[i] = Rand() % (i - 1) + 1;
                if (i <= 100 || Rand() % 5 == 0) val[i] = newval();
                else do val[i] = Rand() % A + 1; while (!cnt[val[i]] || cnt[val[i]] > 7);
            }
            for (int i = 1; i * i <= N; i ++) {
                int v = val[Rand() % N + 1];
                for (int j = 1; j <= i; j ++) {
                    val[Rand() % N + 1] = v;
                }
            }
        } else if (Ty == "rand") {
            for (int i = 2; i <= N; i ++) {
                fath[i] = i >> 1; 
                if (i > N * 0.25) fath[i] = i - 1;
                if (i > N * 0.50) fath[i] = Rand() % 5 + 1;
                if (i > N * 0.75) fath[i] = Rand() % 20 ? i - 1 : Rand() % (N / 4) + N / 4 + 1;
            }
            for (int i = 1; i <= N; i ++) {
                val[i] = newval();
            }
            for (int i = N; i >= 2; i --) {
                if (Rand() % 7) val[fath[i]] = val[i];
            }
            for (int i = 2; i <= N; i ++) {
                if (Rand() % 7) val[i] = val[fath[i]];
            }
        }
        for (int i = 1; i <= Q; i ++) {
            int &x = qry[i].first, &y = qry[i].second;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (qs.count(qry[i]));
            qs.insert(qry[i]);
        }
    }

    fprintf(fin, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d%c", val[i], i < N ? ' ' : '\n');
        assert(1 <= val[i] && val[i] <= A);
    }
    for (int i = 2; i <= N; i ++) {
        fprintf(fin, "%d %d\n", i, fath[i]);
        assert(1 <= fath[i] && fath[i] <= i - 1);
    }
    fprintf(fin, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int x = qry[i].first, y = qry[i].second;
        fprintf(fin, "%d %d\n", x, y);
        assert(1 <= x && x <= N);
        assert(1 <= y && y <= N);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e3, "rand");
    gen_one(2e4, "rand");
    gen_one(2e5, "rand");
    gen_one(2e5, "zhua");
    gen_one(2e5, "high");
    gen_one(2e5, "hehe");
    gen_one(2e5, "haha");
    return 0;
}