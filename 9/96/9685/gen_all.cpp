#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9685);
int pid;
char fn[100];

const int MAX_N = 1 << 20;

int N;
int b[20][20];
int p[MAX_N];
int a[MAX_N][20];

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

void gen(int N_) {
    vector<tuple<int,int,int>> g;
    for (int c = 1, a, b; c <= 50; c ++) {
        for (a = 1; a < c; a ++) {
            b = sqrt(c * c - a * a);
            if (a * a + b * b == c * c && __gcd(a, b) == 1) {
                fprintf(stderr, "a=%d,b=%d,c=%d\n", a, b, c);
                g.push_back(make_tuple(a, b, c));
                break;
            }
        }
    }

    auto check = [] () -> bool {
        auto write = [] () -> void {
            for (int i = 0; i < N; i ++) {
                fprintf(stderr, "b[%d]=", i);
                for (int j = 0; j < N; j ++) {
                    fprintf(stderr, "%d,", b[i][j]);
                }
                fprintf(stderr, "\n");
            }
        };
        int V = 5e7;
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                if (abs(b[i][j]) > V) {
                    fprintf(stderr, "val error\n");
                    write();
                    return false;
                }
            }
        }
        long long la = -1, t;
        for (int i = 0; i < N; i ++) {
            t = 0;
            for (int j = 0; j < N; j ++) {
                t += 1ll * b[i][j] * b[i][j];
            }
            if (la == -1) la = t;
            if (la != t) {
                fprintf(stderr, "len error\n");
                write();
                return false;
            }
        }
        for (int i1 = 0; i1 < N; i1 ++) {
            for (int i2 = i1 + 1; i2 < N; i2 ++) {
                t = 0;
                for (int j = 0; j < N; j ++) {
                    t += 1ll * b[i1][j] * b[i2][j];
                }
                if (t) {
                    fprintf(stderr, "dot error\n");
                    write();
                    return false;
                }
            }
        }
        return true;
    };

    N = N_;
    int V = 5e7 / N;
    V = 5e3;
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            b[i][j] = 0;
        }
        b[i][i] = 1;
        p[i] = i;
    }
    
    for (int s = 1; N >= 2; s <<= 1) {
        int mb = 0;
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                mb = max(mb, b[i][j]);
            }
        }
        if (mb * 5 > V) break;

        int A, B, C;
        do {
            int i = Rand() % g.size();
            A = get<0>(g[i]);
            B = get<1>(g[i]);
            C = get<2>(g[i]);
        } while (mb * C > V);

        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                b[i][j] *= C;
            }
        }

        shuffle(p, p + N, Rand);
        for (int pi = 1; pi < N; pi += 2) {
            int j1 = p[pi - 1], j2 = p[pi];
            if (Rand() & 1) A = -A;
            if (Rand() & 1) B = -B;
            if (Rand() & 1) swap(A, B);
            for (int i = 0; i < N; i ++) {
                int x = b[i][j1] / C, y = b[i][j2] / C;
                b[i][j1] = x * A - y * B;
                b[i][j2] = x * B + y * A;
            }
        }

        if (!check()) exit(0);
    }

    for (int i = 0; i < 1 << N; i ++) p[i] = i;
    shuffle(p, p + (1 << N), Rand);
    for (int i = 0; i < 1 << N; i ++) {
        for (int j = 0; j < N; j ++) {
            a[i][j] = 0;
        }
    }
    for (int k = 0; k < N; k ++) {
        for (int i = 0; i < 1 << N; i ++) {
            if (p[i] >> k & 1) {
                for (int j = 0; j < N; j ++) {
                    a[i][j] += b[k][j];
                }
            }
        }
    }
    V = 5e7;
    for (int j = 0; j < N; j ++) {
        int l = -1e9, r = 1e9, d;
        for (int i = 0; i < 1 << N; i ++) {
            l = max(l, -V - a[i][j]);
            r = min(r, V - a[i][j]);
        }
        fprintf(stderr, "l=%d, r=%d\n", l, r);
        d = Rand() % (r - l + 1) + l;
        d = 0;
        for (int i = 0; i < 1 << N; i ++) {
            a[i][j] += d;
        }
    }

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 0; i < 1 << N; i ++) {
        for (int j = 0; j < N; j ++) {
            fprintf(f, "%d%c", a[i][j], j + 1 < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "my-2.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}

int main() {
    gen(3);
    // for (int i = 1; i <= 20; i ++) {
    //     gen(i);
    // }
    return 0;
}