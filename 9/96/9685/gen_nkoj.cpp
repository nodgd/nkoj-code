#include <cstdio>
#include <random>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

mt19937 Rand;

const int MAX_N = 1 << 20 | 5;

int N;
int b[25][25];
int p[MAX_N];
int a[MAX_N][20];
int ng, g[100][3];

int gcd(int x, int y) {
    for (int t; y; t = x, x = y, y = t % x);
    return x;
}
void init() {
    for (int c = 1, a, b; c <= 50; c ++) {
        for (a = 1; a < c; a ++) {
            b = sqrt(c * c - a * a);
            if (a * a + b * b == c * c && gcd(a, b) == 1) {
                g[ng][0] = a, g[ng][1] = b, g[ng][2] = c, ng ++;
                break;
            }
        }
    }
}

void check_write(const char* rep) {
    fprintf(stderr, "%s\n", rep);
    for (int i = 0; i < N; i ++) {
        fprintf(stderr, "b[%d]=", i);
        for (int j = 0; j < N; j ++) {
            fprintf(stderr, "%d,", b[i][j]);
        }
        fprintf(stderr, "\n");
    }
}
void check() {
    int V = 5e7;
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            if (abs(b[i][j]) > V) {
                check_write("val error");
                exit(0);
            }
        }
    }
    long long la = -1, t;
    for (int i = 0; i < N; i ++) {
        t = 0;
        for (int j = 0; j < N; j ++) {
            t += 1ll * b[i][j] * b[i][j];
        }
        la = la == -1 ? t : la;
        if (la != t) {
            check_write("len error");
            exit(0);
        }
    }
    for (int i1 = 0; i1 < N; i1 ++) {
        for (int i2 = i1 + 1; i2 < N; i2 ++) {
            t = 0;
            for (int j = 0; j < N; j ++) {
                t += 1ll * b[i1][j] * b[i2][j];
            }
            if (t) {
                check_write("dot error");
                exit(0);
            }
        }
    }
}

void gen(int N_) {
    N = N_;
    int V = 5e7 / N;
    Rand.seed(V << 5 | N);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            b[i][j] = 0;
        }
        b[i][i] = 1;
        p[i] = i;
    }
    
    if (N == 1) {
        b[0][0] = Rand() % (V * 2 + 1) - V;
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
            int i = Rand() % ng;
            A = g[i][0], B = g[i][1], C = g[i][2];
        } while (mb * C > V);

        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                b[i][j] *= C;
            }
        }

        for (int i = 0; i < N; i ++) {
            int j = Rand() % (i + 1), t;
            t = p[i], p[i] = p[j], p[j] = t;
        }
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
        check();
    }

    for (int i = 0; i < 1 << N; i ++) {
        p[i] = i;
    }
    for (int i = 0; i < 1 << N; i ++) {
        int j = Rand() % (i + 1), t;
        t = p[i], p[i] = p[j], p[j] = t;
    }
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
        d = Rand() % (r - l + 1) + l;
        for (int i = 0; i < 1 << N; i ++) {
            a[i][j] += d;
        }
    }

    write_int(N), write_char('\n');
    for (int i = 0; i < 1 << N; i ++) {
        for (int j = 0; j < N; j ++) {
            write_int(a[i][j]), write_char(j + 1 < N ? ' ' : '\n');
        }
    }
    write_flush();
}

int main() {
    init();
    gen(20);
    return 0;
}