#include <bits/stdc++.h>

using namespace std;

const int MAX_2B = 1 << 9 | 5;
const int MAX_M = 2520 + 5;
const int P = 999999001;


int T, B, N, M;
int ans[MAX_2B];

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
        static int g[MAX_M], h[MAX_M << 1];
        for (int i = 0, j = 0; i < M; i ++) {
            g[j] += f[i], g[j] -= g[j] >= P ? P : 0;
            j += t.bf, j -= j >= M ? M : 0;
        }
        // printf("f[1]=%d, t.bf=%d, g[10]=%d\n", f[1], t.bf, g[10]);
        for (int i = 0; i < M; i ++) {
            for (int j = 0; j < M; j ++) {
                h[i + j] = (h[i + j] + 1ll * g[i] * t.f[j]) % P;
            }
        }
        for (int i = 0; i < M; i ++) {
            f[i] = (h[i] + h[i + M]) % P;
            h[i] = 0, h[i + M] = 0, g[i] = 0;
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