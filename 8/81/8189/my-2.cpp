#include <bits/stdc++.h>

using namespace std;

const int MAX_2B = 1 << 9 | 5;
const int MAX_M = 2520 + 5;
const int P = 999999001, g = 17;

int T, B, N, M, invM;
int ans[MAX_2B];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void dft(const int a[], int n, int s, int ty, int b[]) {
    static int c[MAX_M], w[MAX_M];
    if (n == 1) return (void)(b[0] = a[0]);
    int o; 
    for (o = 2; n % o; o ++);
    int m = n / o;
    for (int i = 0; i < o; i ++) {
        dft(a + i * s, m, s * o, ty, b + i * m);
    }
    int wn = power_mod(g, (P - 1) + ty * (P - 1) / n);

    // printf("dft: n=%d, s=%d, ty=%d\n", n, s, ty);
    // printf("a=");
    // for (int i = 0; i < n; i ++) printf("%d,", a[i * s]);
    // printf("\n");
    // printf("b=");
    // for (int i = 0; i < n; i ++) printf("%d,", b[i]);
    // printf("\n");
    // printf("w=%d\n", wn);

    for (int i = 0, k = 0, wi = 1; i < n; i ++) {
        for (int j = k, wij = 1; j < n; j += m, wij = 1ll * wij * wi % P) {
            c[i] = (c[i] + 1ll * b[j] * wij) % P;
        }
        k ++, k -= k >= m ? m : 0;
        wi = 1ll * wi * wn % P;
    }
    for (int i = 0; i < n; i ++) {
        b[i] = c[i], c[i] = 0;
    }
    
    // printf("c=");
    // for (int i = 0; i < n; i ++) printf("%d,", c[i]);
    // printf("\n");

    // printf("b=");
    // for (int i = 0; i < n; i ++) printf("%d,", b[i]);
    // printf("\n");
}

struct Data {
    int f[MAX_M], bf;
    void init(int s) {
        for (int i = 0; i < M; i ++) {
            f[i] = 0;
        }
        if (s == -1) {
            f[0] = 1, bf = 1;
        } else {
            bf = B % M;
            for (int i = 1; i < B; i ++) {
                if (s >> i - 1 & 1) f[i % M] = 1;
            }
        }
    }
    void operator *= (const Data &t) {
        static int g[MAX_M], g1[MAX_M], g2[MAX_M];
        for (int i = 0, j = 0; i < M; i ++) {
            g[j] += f[i], g[j] -= g[j] >= P ? P : 0;
            j += t.bf, j -= j >= M ? M : 0;
        }
        dft(g, M, 1, 1, g1);
        dft(t.f, M, 1, 1, g2);
        for(int i = 0; i < M; i ++) {
            g1[i] = 1ll * g1[i] * g2[i] % P;
        }
        dft(g1, M, 1, -1, g);
        for (int i = 0; i < M; i ++) {
            f[i] = 1ll * g[i] * invM % P, g[i] = 0;
        }
        bf = bf * t.bf % M;
    }
    void operator -= (const Data &t) {
        for (int i = 0; i < M; i ++) {
            f[i] -= t.f[i], f[i] += f[i] < 0 ? P : 0;
        }
    }
    void print() {
        printf("{bf=%d, f={", bf);
        for (int i = 0; i < M; i ++) {
            if (f[i]) printf("[%d]=%d, ", i, f[i]);
        }
        if (M > 10) printf("...");
        printf("}");
    }
};

inline int get_gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}
inline int get_lcm(int a, int b) {
    return a / get_gcd(a, b) * b;
}
void init_one(int s, Data &c) {
    static Data a;
    a.init(s), c.init(-1);
    // printf("s=%d\n", s);
    for (int b = N; b; b >>= 1) {
        // printf("   b=%d, ", b);
        // printf("a="), a.print(), printf("  ");
        // printf("c="), c.print(), printf("\n");
        if (b & 1) c *= a;
        if (b > 1) a *= a;
    }
}
void init_all() {
    static Data f[MAX_2B];
    M = 1;
    for (int i = 1; i < B; i ++) {
        M = get_lcm(M, i);
    }
    invM = power_mod(M, P - 2);
    // printf("M=%d\n", M);
    for (int s = 1; s < 1 << B - 1; s ++) {
        init_one(s, f[s]);
        // printf("s=%x, f={", s);
        // for (int i = 0; i < M; i ++) {
        //     if (f[s].f[i]) {
        //         printf("[%d]=%d, ", i, f[s].f[i]);
        //     }
        // }
        // printf("}\n");
        // fflush(stdout);
    }
    for (int i = 1; i < B; i ++) {
        for (int s = 0; s < 1 << B - 1; s ++) {
            if (s >> i - 1 & 1) {
                f[s] -= f[s ^ 1 << i - 1];
            }
        }
    }
    for (int s = 1; s < 1 << B - 1; s ++) {
        int m = 1;
        for (int i = 1; i < B; i ++) {
            if (s >> i - 1 & 1) m = get_lcm(m, i);
        }
        for (int i = 0; i < M; i += m) {
            ans[s] += f[s].f[i];
            ans[s] -= ans[s] >= P ? P : 0;
        }
    }
    for (int i = 1; i < B; i ++) {
        for (int s = 0; s < 1 << B - 1; s ++) {
            if (s >> i - 1 & 1) {
                ans[s] += ans[s ^ 1 << i - 1];
                ans[s] -= ans[s] >= P ? P : 0;
            }
        }
    }
}

int main() {
    // srand(time(0));
    // static int a[MAX_M];
    // static int b[MAX_M], p[MAX_M];
    // static int c[MAX_M], d[MAX_M], t[MAX_M];
    // M = 60;
    // invM = power_mod(M, P - 2);
    // for (int i = 0; i < M; i ++) a[i] = rand();
    // for (int i = 1; i < M; i ++) {
    //     p[i] = i * 7 % M;
    // }
    // for (int i = 0; i < M; i ++) b[i] = a[p[i]];
    // printf("a=");
    // for (int i = 0; i < M; i ++) printf("%d,", a[i]);
    // printf("\n");
    // printf("b=");
    // for (int i = 0; i < M; i ++) printf("%d,", b[i]);
    // printf("\n");

    // dft(a, M, 1, 1, t);
    // for (int i = 0; i < M; i ++) c[i] = t[p[i]];
    // dft(b, M, 1, 1, d);

    // int sc = 0, sd = 0;
    // for (int i = 0; i < M; i ++) {
    //     sc += c[i], sc -= sc >= P ? P : 0;
    //     sd += d[i], sd -= sd >= P ? P : 0;
    // }
    // printf("sc=%d, sd=%d\n", sc, sd);

    // printf("c=");
    // for (int i = 0; i < M; i ++) printf("%d,", c[i]);
    // printf("\n");
    // printf("d=");
    // for (int i = 0; i < M; i ++) printf("%d,", d[i]);
    // printf("\n");

    // return 0;

    
    scanf("%d%d%d", &B, &N, &T);
    init_all();
    for (; T --; ) {
        static char str[15];
        scanf("%s", str);
        int s = 0;
        for (int i = 1; i < B; i ++) {
            s |= (str[i] - '0') << i - 1;
        }
        printf("%d\n", ans[s]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}