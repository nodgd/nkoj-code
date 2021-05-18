#include <bits/stdc++.h>

using namespace std;

const int MAX_2B = 1 << 9 | 5;
const int MAX_M = 2520 + 15;
const int P = 999999001, g = 17;

int B, N;
int M, ans[MAX_2B];

inline int power_mod(register int a, register int b) {
    register int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
inline int get_gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}
inline int get_lcm(int a, int b) {
    return a / get_gcd(a, b) * b;
}

namespace DFT {
    int invM;
    int On, O[10];  // M的质因数
    int rev[MAX_M]; // DFT要先换位置
    int w_[10][MAX_M << 3];  // DFT的单位根打表，至多预处理7个周期

    void init() {
        invM = power_mod(M, P - 2);
        On = 0;
        for (int m = M, o; m > 1; m /= o) {
            for (o = 2; m % o; o ++);
            O[++ On] = o;
        }
        for (int i = 0, t; i < M; i ++) {
            rev[t = i] = 0;
            for (int oo = On; oo >= 1; oo --) {
                int o = O[oo];
                rev[i] = rev[i] * o + t % o;
                t /= o;
            }
        }
        w_[0][0] = 1;
        for (int oo = 1, o, m = 1; oo <= On; oo ++, m *= o) {
            int n = m * (o = O[oo]), *w = w_[oo];
            int wn = power_mod(g, (P - 1) / n);
            for (int i = w[0] = 1; i < n; i ++) w[i] = 1ll * w[i - 1] * wn % P;
            for (int i = n; i < n * o; i ++) w[i] = w[i - n];
        }
    }

    void dft_few(int a[], int ty) { // 如果很少项 a[i] != 0 则暴力DFT或者IDFT
        static int b[MAX_M];
        int *w = w_[On];
        for (int i = 0; i < M; i ++) {
            if (a[i] == 0) continue;
            for (int j = 0, ij = 0; j < M; j ++, ij += i, ij -= ij >= M ? M : 0) {
                b[j] = (b[j] + 1ll * a[i] * w[ij]) % P;
            }
        }
        for (int i = 0; i < M; i ++) a[i] = b[i], b[i] = 0;
        if (ty != -1) return;
        for (int i = 0; i < M; i ++) a[i] = 1ll * a[i] * invM % P;
        for (int i = 1; i < M - i; i ++) swap(a[i], a[M - i]);
    }
    void dft(int a[], int ty) { // 根据数量决定用普通DFT或者IDFT
        static int a_[MAX_M];
        int *b = a, *c = a_, cnt = 0;
        if (ty == 1) {
            for (int i = 0; i < M; i ++) cnt += a[i] > 0;
            if (cnt <= 10) return dft_few(a, ty);
        }
        for (int i = 0; i < M; i ++) c[rev[i]] = b[i], b[i] = 0;
        swap(b, c);
        for (int oo = 1, o, m = 1; oo <= On; oo ++, m *= o) {
            int n = m * (o = O[oo]), *w = w_[oo];
            for (int p = 0; p < M; p += n) {
                for (int I = 0, k = 0; I < n; I ++, k ++, k -= k >= m ? m : 0) {    // I = i * m + k, J = j * m + k
                    register long long ci = 0;
                    for (register int j = 0, *bJ = b + p + k, *wIj = w; j < o; j ++, bJ += m, wIj += I) {   
                        ci = ci + 1ll * *bJ * *wIj; // c[p + I] += b[p + J] * w[I * j]
                    }
                    c[p + I] = ci % P;
                }
            }
            for (int i = 0; i < M; i ++) b[i] = 0;
            swap(b, c);
        }
        if (b != a) for (int i = 0; i < M; i ++) a[i] = b[i], b[i] = 0;
        if (ty != -1) return;
        for (int i = 0; i < M; i ++) a[i] = 1ll * a[i] * invM % P;
        for (int i = 1; i < M - i; i ++) swap(a[i], a[M - i]);
    }
}


void init_all() {
    for (int i = M = 1; i < B; i ++) M = get_lcm(M, i);
    DFT::init();

    // 将 B^0 ... B^(N-1) mod M 按数值分组，并计算出现的次数
    static int Rn, Rb[20], Rt[20], Rtm;
    Rn = 0;
    for (int b = 1, n = 0, k; n < N; n ++, b = b * B % M) {
        for (k = 0; k < Rn && Rb[k] != b; k ++);
        if (k == Rn) {
            Rb[Rn ++] = b;
        } else if (n + (n - k) <= N) {
            int t = (N - n) / (n - k);
            for (int i = k; i < Rn; i ++) Rt[i] += t;
            n += t * (n - k);
        }
        Rt[k] += n < N;
    }
    for (int k = 0; k < Rn; k ++) Rtm = max(Rtm, Rt[k]);

    // f[s][i]: 可以用集合s的数字且modM=i的N位数有多少个
    static int f[MAX_2B][MAX_M], tm = 10;
    // 先暴力处理出现次数<=tm的位
    for (int s = 1; s < 1 << B - 1; s ++) {
        static int f_[MAX_M];
        int *a = f[s], *b = f_;
        a[0] = 1;
        for (int k = 0; k < Rn; k ++) {
            if (Rt[k] > tm) continue;
            for (int t = 1, rb = Rb[k]; t <= Rt[k]; t ++) {
                for (int i = 0; i < M; i ++) {
                    for (int x = 1, j = (i + rb) % M; x < B; x ++, j += rb, j -= j >= M ? M : 0) {
                        if (s >> x - 1 & 1) {
                            b[j] += a[i], b[j] -= b[j] >= P ? P : 0;
                        }
                    }
                }
                for (int i = 0; i < M; i ++) a[i] = 0;
                swap(a, b);
            }
        }
        if (a != f[s]) for (int i = 0; i < M; i ++) b[i] = a[i], a[i] = 0;
    }
    if (Rtm > tm) {  //如果有超过tm次的位，用DFT来加速
        static int fa[MAX_2B][MAX_M], fb[MAX_2B][MAX_M], c[MAX_M];
        for (int s = 1; s < 1 << B - 1; s ++) DFT::dft(f[s], 1);
        for (int s = 1; s < 1 << B - 1; s += 2) {   // 将可能用到的低阶多项式DFT
            int *a = fa[s];
            for (int i = 0; i < M; i ++) a[i] = 0;
            for (int i = 1; i < B; i ++) a[i % M] = s >> i - 1 & 1;
            DFT::dft_few(a, 1);
        }
        for (int k = 0, last_t = -1; k < Rn; k ++) {    // 等效的数位一起算
            if (Rt[k] <= tm) continue;
            int rb = Rb[k], rt = Rt[k];
            if (rt != last_t) { // 如果出现次数相同，则无需重新快速幂
                for (int s = 1; s < 1 << B - 1; s += 2) {
                    int *a = fa[s], *b = fb[s];
                    for (int i = 0; i < M; i ++) b[i] = power_mod(a[i], rt);
                }
                last_t = rt;
            }
            for (int ss = 1; ss < 1 << B - 1; ss += 2) {    // 用点值计算，将fb[ss]的点值偏移和复合得到fc[s]
                for (int s = ss, o = 0; s < 1 << B - 1; s <<= 1, o ++) {
                    int *b = fb[ss], *w = DFT::w_[DFT::On], *fs = f[s];
                    int o_rb_rt = 1ll * o * rb * rt % M;
                    for (int i = 0, jb = 0, jw = 0; i < M; i ++) {
                        c[i] = 1ll * b[jb] * w[jw] % P;
                        jb += rb, jb -= jb >= M ? M : 0;
                        jw += o_rb_rt, jw -= jw >= M ? M : 0;
                    }
                    for (int i = 0; i < M; i ++) fs[i] = 1ll * fs[i] * c[i] % P, c[i] = 0;
                }
            }
        }
        for (int s = 1; s < 1 << B - 1; s ++) DFT::dft(f[s], -1);
    }

    // 两次子集容斥统计答案
    for (int i = 1; i < B; i ++) {
        for (int s = 0; s < 1 << B - 1; s ++) {
            if (s >> i - 1 & 1) {
                register int *f1 = f[s], *f0 = f[s ^ 1 << i - 1];
                for (register int j = 0; j < M; j ++) {
                    f1[j] -= f0[j], f1[j] += f1[j] < 0 ? P : 0;
                }
            }
        }
    }
    for (int s = 0, m; s < 1 << B - 1; s ++) {
        for (int i = m = 1; i < B; i ++) {
            if (s >> i - 1 & 1) m = get_lcm(m, i);
        }
        int *fs = f[s];
        for (int i = 0; i < M; i += m) {
            ans[s] += fs[i], ans[s] -= ans[s] >= P ? P : 0;
        }
    }
    for (int i = 1; i < B; i ++) {
        for (int s = 0; s < 1 << B - 1; s ++) {
            if (s >> i - 1 & 1) {
                ans[s] += ans[s ^ 1 << i - 1], ans[s] -= ans[s] >= P ? P : 0;
            }
        }
    }
}

int main() {
    int T, s;
    char v[15];
    scanf("%d%d%d", &B, &N, &T);
    init_all();
    for (; T --; ) {
        scanf("%s", v), s = 0;
        for (int i = 1; i < B; i ++) s |= (v[i] - '0') << i - 1;
        printf("%d\n", ans[s]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}