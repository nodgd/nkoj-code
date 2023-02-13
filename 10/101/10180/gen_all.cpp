#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10180);
int pid;
char fn[1000];

const int MAX_N = 150 + 5;
const int MAX_M = 300000 + 5;
const int MAX_Q = 50000 + 5;

int N, M, Q;
pair<int,int> e[MAX_M], q[MAX_Q];
int gr[MAX_N], et[MAX_M];


void gen_one(int N_, int M_, int Q_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    N = N_, M = M_, Q = Q_;
    static int m[MAX_M], nm;
    nm = 100, nm = min(nm, (int)(M * 0.8));
    for (int i = 1; i <= nm; i ++) m[i] = 0;
    for (int i = 1; i <= M; i ++) m[Rand() & 5 == 0 ? nm - Rand() % 3 : Rand() % nm + 1] ++;
    for (int k = 1, l = 1, r; k <= nm; k ++, l = r + 1) {
        r = l + m[k] - 1;
        static int p[MAX_N], s[MAX_N], ns;
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        ns = 0;
        for (int i = 1; i <= N; i ++) ns += Rand() % 4 ? 1 : 0;
        ns = max(ns, 1);
        for (int i = 1; i <= ns; i ++) s[i] = 0;
        for (int i = 1; i <= N; i ++) s[Rand() % ns + 1] ++;
        for (int i = 1, ll = 1, rr; i <= ns; i ++, ll = rr + 1) {
            rr = ll + s[i] - 1;
            for (int j = ll; j <= rr; j ++) gr[p[j]] = i;
        }
        for (int j = l; j <= r; j ++) {
            int x, y;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y || gr[x] != gr[y]);
            e[j] = make_pair(x, y);
            et[j] = k;
        }
    }
    if (Ty == 1) {
        static int f[MAX_Q];
        for (int i = 1; i <= Q; i ++) f[i] = 0;
        for (int i = 1; i < M; i ++) f[Rand() % Q + 1] ++;
        for (int i = 1; i <= Q; i ++) {
            q[i].first = max(1, q[i - 1].first);
            q[i].second = max(q[i].first, q[i - 1].second) + f[i];
            if (i <= Q * 0.7) {
                if (q[i].second - q[i].first > M / nm) {
                    q[i].first = q[i].second - Rand() % (M / nm);
                }
            } else if (i <= Q * 0.9) {
                q[i].first += Rand() % (int)(1.8 * f[i] + 1);
                q[i].first = min(q[i].first, q[i].second);
            } else {
                q[i].first += Rand() % (int)(2.6 * f[i] + 1);
                q[i].first = min(q[i].first, q[i].second);
            }
        }
    } else if (Ty == 0) {
        for (int i = 1; i <= Q; i ++) {
            int &l = q[i].first, &r = q[i].second;
            if (Rand() % 3) {
                l = Rand() % M + 1;
                r = Rand() % M + 1;
                if (l > r) swap(l, r);
            } else {
                do {
                    l = Rand() % M + 1;
                    r = l + Rand() % (M / nm);
                } while (r > M);
            }
        }
    } else {
        for (int i = 1; i <= Q; i ++) {
            int &l = q[i].first, &r = q[i].second;
            l = Rand() % M + 1;
            r = Rand() % M + 1;
            if (l > r) swap(l, r);
        }
    }


    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        assert(1 <= e[i].first && e[i].first <= N);
        assert(1 <= e[i].second && e[i].second <= N);
        assert(e[i].first != e[i].second);
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%d %d\n", q[i].first, q[i].second);
        assert(1 <= q[i].first);
        assert(q[i].first <= q[i].second);
        assert(q[i].second <= M);
        if (Ty == 1) {
            assert(q[i - 1].first <= q[i].first);
            assert(q[i - 1].second <= q[i].second);
        }
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    // gen_one(50, 1000, 1000, 0);
    // gen_one(50, 1000, 1000, 0);
    // gen_one(50, 1000, 1000, 0);
    // gen_one(150, 300000, 50000, 1);
    // gen_one(150, 300000, 50000, 1);
    // gen_one(150, 300000, 50000, 1);
    // gen_one(150, 300000, 50000, 1);
    // gen_one(150, 300000, 50000, 0);
    // gen_one(150, 300000, 50000, 0);
    // gen_one(150, 300000, 50000, 0);

    pid = 100;
    gen_one(6, 20, 10, 2);
    return 0;
}