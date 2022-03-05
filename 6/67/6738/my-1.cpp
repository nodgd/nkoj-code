#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1005;
typedef bitset<MAX_N> Vec;
typedef bitset<MAX_N << 1> Poly;

mt19937 Rand(0x6738);
int N, M, Q;
char buf[MAX_N];
Vec a[MAX_N], b[MAX_N];
Poly f;

void get_poly() {
    static Vec c, d, e, ei, ei_max, s[MAX_N], si[MAX_N];
    static int ss[MAX_N], m, m_max;
    for (int tim = 0; ; tim ++) {
        for (int i = 0; i < N; i ++) {
            c[i] = Rand() & 1;
        }
        for (int i = 0; i < N; i ++) {
            ss[i] = 0;
        }

        // printf("c=");
        // for (int i = 0; i < N; i ++) {
        //     printf("%d", (int)c[i]);
        // }
        // printf("\n");

        d = c;
        for (int &i = m = 0; i <= N; i ++) {
            e = d;
            // printf("i=%d, d=");
            // for (int ii = 0; ii < N; ii ++) {
            //     printf("%d", (int)d[ii]);
            // }
            // printf("\n");
            ei = 0, ei[i] = 1;
            for (int j = 0; j < N; j ++) {
                if (e[j]) {
                    if (ss[j]) {
                        e ^= s[j], ei ^= si[j];
                    } else {
                        s[j] = e, si[j] = ei;
                        ss[j] = 1;
                        break;
                    }
                }
            }
            // for (int ii = 0; ii < N; ii ++) {
            //     if (!ss[ii]) continue;
            //     printf("s[%d]=", ii);
            //     for (int jj = 0; jj < N; jj ++) {
            //         printf("%d", (int)s[ii][jj]);
            //     }
            //     printf("    ");
            //     printf("si[%d]=", ii);
            //     for (int jj = 0; jj < N; jj ++) {
            //         printf("%d", (int)si[ii][jj]);
            //     }
            //     printf("\n");
            // }
            // printf("\n");
            if (e.none()) {
                break;
            }
            for (int j = 0; j < N; j ++) {
                e[j] = (a[j] & d).count() & 1;
            }
            d = e;
        }
        if (m_max < m) {
            m_max = m;
            ei_max = ei;
        }
        if (m == N || tim > 20 && m == m_max) {
            break;
        }
    }
    // printf("m=%d\n", m);
    M = m_max;
    for (int j = 0; j <= M; j ++) {
        f[j] = ei_max[j];
    }
}
Poly poly_mul_mod(Poly a, Poly b) {
    Poly c;
    for (int i = 0; i < M; i ++) {
        if (b[i]) {
            c ^= a << i;
        }
    }
    for (int i = M - 1 << 1; i >= M; i --) {
        if (c[i]) {
            c ^= f << i - M;
        }
    }
    return c;
}

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%s", buf);
        for (int j = 0; j < N; j ++) {
            a[i][j] = buf[j] - '0';
        }
    }
    get_poly();
    // printf("f=");
    // for (int i = 0; i <= N; i ++) {
    //     printf("%d", (int)f[i]);
    // }
    // printf("\n");

    scanf("%s", buf);
    for (int j = 0; j < N; j ++) {
        b[0][j] = buf[j] - '0';
    }
    for (int i = 1; i <= M; i ++) {
        for (int j = 0; j < N; j ++) {
            b[i][j] = (a[j] & b[i - 1]).count() & 1;
        }
    }
    for (scanf("%d", &Q); Q --; ) {
        static Poly s, t;
        static Vec res;
        static int r;
        scanf("%d", &r);
        s = 0, s[1] = 1;
        t = 0, t[0] = 1;
        for (; r; r >>= 1) {
            if (r & 1) {
                t = poly_mul_mod(t, s);
            }
            s = poly_mul_mod(s, s);
        }
        res = 0;
        for (int i = 0; i <= M; i ++) {
            if (t[i]) {
                res ^= b[i];
            }
        }
        for (int i = 0; i < N; i ++) {
            buf[i] = '0' + res[i];
        }
        printf("%s\n", buf);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}