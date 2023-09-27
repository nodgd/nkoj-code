#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1077a);
int pid;
char fn[10000];

const int MAX_A = 1e7 + 5;
const int MAX_N = 100000 + 5;

int A = 1e7;
char is_prime[MAX_A];
int pn, prime[MAX_A >> 3];
int vp[MAX_A], dc[MAX_A], b[MAX_A];

void init_prime() {
    for (int i = 2; i <= A; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= A; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            vp[i] = 1, dc[i] = 2;
        }
        for (int j = 1; j <= pn && i * prime[j] <= A; j ++) {
            int k  = i * prime[j];
            is_prime[k] = 0;
            if (i % prime[j] == 0) {
                vp[k] = vp[i] + 1;
                dc[k] = dc[i] / vp[k] * (vp[k] + 1);
                break;
            } else {
                vp[k] = 1;
                dc[k] = dc[i] * 2;
            }
        }
    }
    for (int i = 1; i <= A; i ++) b[i] = i;
    sort(b + 1, b + 1 + A, [] (int x, int y) {
        return dc[x] > dc[y];
    });
}


void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d-origin.txt", ++ pid);
    FILE *f = fopen(fn, "w");

    int K = ~pid & 1;
    if (Ty == "sample") K = 0;
    if (Ty == "ka") K = 1;
    int Q = N;
    if (3 <= pid && pid <= 8) {
        (Rand() & 1 ? N : Q) -= Rand() % (N / 100) + 1;
    }

    static int a[MAX_N], fath[MAX_N], hei[MAX_N];
    if (Ty == "rand" || N <= 100) {
        for (int i = 2; i <= N; i ++) {
            fath[i] = Rand() % (i - 1) + 1;
        }
    } else if (Ty == "ka") {
        int n1 = N * 0.15;
        int n2 = N * 0.25;
        int n3 = N * 0.50;
        for (int i = 2; i <= N; i ++) {
            if (i <= n1) {
                fath[i] = i - 1;
            } else if (i <= n2) {
                fath[i] = i - 1 - Rand() % 20;
            } else if (i <= n3) {
                fath[i] = i - 1;
            } else {
                fath[i] = i - n2;
            }
        }
    } else {
        int S = sqrt(N * 0.5);
        for (int i = 2; i <= N; i ++) {
            fath[i] = i - 1;
            if (i > N * 0.8) {
                if (Rand() % 3) fath[i] = N * 0.8 - Rand() % 3;
            } else if (i > N * 0.5) {
                fath[i] = i - 1 - Rand() % 3;
            } else if (i % S == 1) {
                int j = i / S + 1 >> 1;
                fath[i] = j * S - (S / 3) - Rand() % (S / 3);
            }
        }
    }

    for (int i = 1; i <= N; i ++) hei[i] = 1;
    for (int i = N; i >= 2; i --) {
        hei[fath[i]] = max(hei[fath[i]], hei[i] + 1);
    }
    if (Ty == "a200" || pid == 101) {
        int A_ = Ty == "a200" ? 200 : 15;
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % A_ + 1;
        }
    } else if (Ty == "ka") {
        int n2 = N * 0.25;
        int n3 = N * 0.50;
        for (int i = 1; i <= N; i ++) {
            if (i <= n2) {
                int j = Rand() % 1000 + 1;
                a[i] = b[j];
            } else if (i <= n3) {
                a[i] = A - Rand() % (A / 3);
            } else {
                a[i] = prime[pn - Rand() % (pn / 3)];
            }
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            int k = Rand() % 20;
            if (hei[i] == 0 && Rand() % 3) k = 0;
            if (k == 0) {
                a[i] = prime[Rand() % pn + 1];
            } else if (k < 12) {
                int j = Rand() % 1000 + 1;
                a[i] = b[j];
            } else if (k < 13) {
                a[i] = prime[Rand() % pn + 1];
            } else if (k < 19) {
                int p = prime[Rand() % min(pn, 25) + 1];
                assert(2 <= p && p <= 100);
                int q = log(A) / log(p) + 1e-7;
                q = Rand() % q + 1;
                for (a[i] = 1; q --; a[i] *= p);
                assert(1 <= a[i] && a[i] <= A);
            } else {
                a[i] = A - Rand() % (A / 3);
            }
        }
    }

    fprintf(f, "%d %d\n", K, N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    if (Ty == "ka") {
        static pair<int,int> e[MAX_N];
        for (int i = 2; i <= N; i ++) e[i - 1] = make_pair(fath[i], i);
        shuffle(e + 1, e + N, Rand);
        for (int i = 1; i < N; i ++) {
            int x = e[i].first, y = e[i].second;
            if (Rand() & 1) swap(x, y);
            fprintf(f, "%d %d\n", x, y);
        }
    } else {
        for (int i = 2; i <= N; i ++) {
            fprintf(f, "%d %d\n", fath[i], i);
        }
    }
    fprintf(f, "%d\n", Q);
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int u, d, n1 = N * 0.15;
        do {
            u = Rand() % N + 1;
            if (Ty == "ka") {
                u = Rand() % n1 + 1;
            }
            d = Rand() % (hei[u] + 1);
        } while (qs.count(make_pair(u, d)));
        fprintf(f, "%d %d\n", u, d);
        qs.insert(make_pair(u, d));
    }
    fclose(f);
    sprintf(fn, "std_trans.exe data/%d-origin.txt data/%d.in data/%d.out", pid, pid, pid);
    system(fn);
}

int main() {
    init_prime();

    pid = 100;
    gen_one(7, "sample");
    gen_one(10, "sample");
    gen_one(100000, "sample");

    pid = 0;
    gen_one(2000);
    gen_one(2000);
    gen_one(30000);
    gen_one(30000);
    gen_one(100000, "a200");
    gen_one(100000, "a200");
    gen_one(100000, "rand");
    gen_one(100000, "rand");
    gen_one(100000);
    gen_one(100000);

    gen_one(100000, "ka");
    return 0;
}