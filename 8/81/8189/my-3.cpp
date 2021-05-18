#include <bits/stdc++.h>

using namespace std;

const int MAX_2B = 1 << 9 | 5;
const int MAX_M = 2520 + 5;
const int P = 999999001, g = 17;

int T, B, N, M;
int ans[MAX_2B];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
int invM;
int On, O[10];
int rev[MAX_M], w_[10][MAX_M << 3];

void dft_init() {
    invM = power_mod(M, P - 2);
    for (int m = M, o; m > 1; m /= o) {
        for (o = 2; m % o; o ++);
        O[++ On] = o;
    }
    // printf("O=");
    // for (int oo = 1; oo <= On; oo ++) printf("%d,", O[oo]);
    // printf("\n");
    for (int i = 0; i < M; i ++) {
        rev[i] = 0;
        int t = i;
        for (int oo = On; oo >= 1; oo --) {
            int o = O[oo];
            rev[i] = rev[i] * o + t % o;
            t /= o;
        }
        // printf("rev[%d]=%d\n", i, rev[i]);
    }
    for (int oo = 1, o, m = 1; oo <= On; oo ++, m *= o) {
        int n = m * (o = O[oo]), *w = w_[oo];
        int wn = power_mod(g, (P - 1) / n);
        for (int i = w[0] = 1; i < n << 3; i ++) {
            w[i] = 1ll * w[i - 1] * wn % P;
        }
    }
}

// void dft(int a[], int ty) {
//     static int a_[MAX_M];
//     int *b = a, *c = a_;

//     for (int i = 0; i < M; i ++) c[rev[i]] = b[i], b[i] = 0;
//     swap(b, c);
//     for (int oo = 1, o, m = 1; oo <= On; oo ++, m *= o) {
//         int n = m * (o = O[oo]), *w = w_[oo];
//         for (int p = 0; p < M; p += n) {
//             for (int I = 0, k = 0; I < n; I ++, k ++, k -= k >= m ? m : 0) {    // I = i * m + k, J = j * m + k
//                 register long long ci = 0;
//                 for (register int j = 0, *bJ = b + p + k, *wIj = w; j < o; j ++, bJ += m, wIj += I) {   
//                     ci = ci + 1ll * *bJ * *wIj; // c[p + I] += b[p + J] * w[I * j]
//                 }
//                 c[p + I] = ci % P;
//             }
//         }
//         for (int i = 0; i < M; i ++) b[i] = 0;
//         swap(b, c);
//     }
//     if (b != a) for (int i = 0; i < M; i ++) a[i] = b[i], b[i] = 0;
//     if (ty != -1) return;
//     for (int i = 0; i < M; i ++) a[i] = 1ll * a[i] * invM % P;
//     for (int i = 1; i < M - i; i ++) swap(a[i], a[M - i]);
// }

void dft(int a[], int ty) {
    static int c[MAX_M];
    for (int i = 0; i < M; i ++) c[rev[i]] = a[i];
    for (int i = 0; i < M; i ++) a[i] = c[i], c[i] = 0;
    
    // printf("dft: a=");
    // for (int i = 0; i < M; i ++) printf("%d,", a[i]);
    // printf("\n");

    for (int oo = 1, o, m = 1; oo <= On; oo ++, m *= o) {
        int n = m * (o = O[oo]), *w = w_[oo];
        // printf("dft: m=%d, o=%d, n=%d, wn=%d\n", m, o, n, w[1]);
        for (int *b = a; b - a < M; b += n) {
            for (int im_k = 0, k = 0; im_k < n; im_k ++, k ++, k -= k >= m ? m : 0) {
                register long long ci = 0;
                for (register int j = 0, *bj = b + k, *wij = w; j < o; j ++, bj += m, wij += im_k) {
                    ci = ci + 1ll * *bj * *wij;
                }
                c[im_k] = ci % P;
            }
            for (int i = 0; i < n; i ++) {
                b[i] = c[i], c[i] = 0;
            }
        }
    }
    // printf("\n");
    if (ty != -1) return;
    for (int i = 0; i < M; i ++) a[i] = 1ll * a[i] * invM % P;
    for (int i = 1; i < M - i; i ++) swap(a[i], a[M - i]);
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
        static int g1[MAX_M], g2[MAX_M];
        for (int i = 0, j = 0; i < M; i ++) {
            g1[j] += f[i], g1[j] -= g1[j] >= P ? P : 0;
            j += t.bf, j -= j >= M ? M : 0;
            g2[i] = t.f[i];
        }
        
        // printf("g1=");
        // for (int i = 0; i < M; i ++) printf("%d,", g1[i]);
        // printf("\n");
        // printf("g2=");
        // for (int i = 0; i < M; i ++) printf("%d,", g2[i]);
        // printf("\n");

        dft(g1, 1), dft(g2, 1);
        for(int i = 0; i < M; i ++) {
            f[i] = 1ll * g1[i] * g2[i] % P;
            g1[i] = 0, g2[i] = 0;
        }
        dft(f, -1);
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
    // printf("M=%d\n", M);
    dft_init();
    for (int s = 1; s < 1 << B - 1; s ++) {
        init_one(s, f[s]);

        // printf("f[%d]={ ", s);
        // for (int i = 0; i < M; i ++) {
        //     if (f[s].f[i]) printf("[%d]=%d, ", i, f[s].f[i]);
        // }
        // printf("}\n");
        // break;
        
        int sf = 0;
        for (int i = 0; i < M; i ++) {
            sf += f[s].f[i];
            sf -= sf >= P ? P : 0;
        }
        // printf("s=%x, sf=%d\n", s, sf);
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
    // static int a[MAX_M] = {1, 2, 4};
    // static int b[MAX_M] = {1, 2, 4};
    // static int c[MAX_M], d[MAX_M];
    // M = 60;
    // for (int i = 0; i < M; i ++) {
    //     for (int j = 0; j < M; j ++) {
    //         c[i + j] = (c[i + j] + 1ll * a[i] * b[j]) % P;
    //     }
    // }
    // dft(a, M, 1, 1, d);

    // dft_init();
    // printf("a=");
    // for (int i = 0; i < M; i ++) printf("%d,", a[i]);
    // printf("\n");

    // dft(a, 1);

    // printf("a=");
    // for (int i = 0; i < M; i ++) printf("%d,", a[i]);
    // printf("\n");
    // printf("d=");
    // for (int i = 0; i < M; i ++) printf("%d,", d[i]);
    // printf("\n");



    // dft(b, 1);
    // printf("b=");
    // for (int i = 0; i < M; i ++) printf("%d,", b[i]);
    // printf("\n");

    // for (int i = 0; i < M; i ++) a[i] = 1ll * a[i] * b[i] % P;
    // dft(a, -1);

    // printf("a=");
    // for (int i = 0; i < M; i ++) printf("%d,", a[i]);
    // printf("\n");
    // printf("c=");
    // for (int i = 0; i < M; i ++) printf("%d,", c[i]);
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