#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x103a);
int sid, pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

int N, A, a[MAX_N];
char is_prime[MAX_N];
vector<int> b;

void init() {
    A = 1e6;
    for (int i = 2; i <= A; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= A; i ++) {
        if (is_prime[i]) {
            for (int j = i << 1; j <= N; j += i) {
                is_prime[j] = 0;
            }
        }
    }
    for (int i = 1; i <= A; i *= 2) {
        for (int j = i; j <= A; j *= 3) {
            for (int k = j; k <= A; k *= 5) {
                b.push_back(k);
            }
        }
    }
    sort(b.begin(), b.end());
}

void gen_one(int N_, int Ty) {
    if (sid == 2 && Ty != 3 && Ty != 7) return;
    if (sid == 3 && Ty != 4 && Ty != 5) return;

    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    N = N_;
    A = 1e6;

    if (Ty == 1) {          // 纯随机
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % A + 1;
        }
    } else if (Ty == 2) {   // 只包含质因数2,3,5
        for (int i = 1; i <= N; i ++) {
            a[i] = b[Rand() % (int)b.size()];
        }
    } else if (Ty == 3) {   // 倍数链
        vector<int> c;
        for (int i = 1; i <= A; ) {
            c.push_back(i);
            while (1) {
                int j = Rand() % 10 + 1;
                if (is_prime[j]) {
                    i *= j;
                    break;
                }
            }
        }
        for (int i = 1; i <= N; i ++) {
            a[i] = c[Rand() % (int)c.size()];
        }
    } else if (Ty == 4) {   // 两两互质
        for (int i = 1; i <= N; i ++) {
            do {
                a[i] = Rand() % A + 1;
                for (int j = 1; j < i; j ++) {
                    if (__gcd(a[i], a[j]) != 1) {
                        a[i] = 0;
                        break;
                    }
                }
            } while (!a[i]);
        }
        shuffle(a + 1, a + 1 + N, Rand);
    } else if (Ty == 5) {   // 大质数，两两互质
        set<int> sa;
        for (int i = 1; i <= N; i ++) {
            do {
                a[i] = A - Rand() % (A / 20);
            } while (!is_prime[a[i]] || sa.count(a[i]));
            sa.insert(a[i]);
        }
    } else if (Ty == 6) {   // 大质数，很多相同
        for (int i = 1; i <= N; i ++) {
            if (i == 1 || Rand() % 5 == 0) {
                do {
                    a[i] = A - Rand() % (A / 20);
                } while (!is_prime[a[i]]);
            } else {
                a[i] = a[Rand() % (i - 1) + 1];
            }
        }
    } else if (Ty == 7) {   // x, 2x, 4x
        int x = Rand() % (A / 4);
        for (int i = 1; i <= N; i ++) {
            a[i] = (1 << Rand() % 3) * x;
        }
    }

    fprintf(f, "%d %d\n", sid, N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    f = fopen(fn, "w");
    fprintf(f, "answer: OK.\n");
}

int main() {
    init();

    sid = 1, pid = 0;
    for (int i = 1; i <= 7; i ++) {
        gen_one(4, i), gen_one(4, i);
    }

    sid = 2, pid = 0;
    gen_one(20, 3), gen_one(20, 3), gen_one(20, 3), gen_one(20, 3), gen_one(20, 3);
    gen_one(20, 7), gen_one(20, 7), gen_one(20, 7), gen_one(20, 7), gen_one(20, 7);

    sid = 3, pid = 0;
    gen_one(100, 4), gen_one(100, 4), gen_one(100, 4), gen_one(100, 4), gen_one(100, 4);
    gen_one(100, 5), gen_one(100, 5), gen_one(100, 5), gen_one(100, 5), gen_one(100, 5);

    sid = 4, pid = 0;
    for (int i = 1; i <= 7; i ++) {
        gen_one(100, i), gen_one(100, i), gen_one(100, i), gen_one(100, i);
    }
    return 0;
}