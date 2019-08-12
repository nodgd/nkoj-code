#include <cstdio>

using namespace std;

typedef unsigned short uint16;
typedef unsigned int uint32;

const int MAX_V = 5000000 * 23 + 5;
const int MAX_PC = 6572650 + 5;
const int MAX_N = 23 + 5;

int N;
int K;
int a[MAX_N];
int ans;
int prime_cnt;
uint16 prime[MAX_PC];
uint32 not_prime[MAX_V + 31 >> 5];

void init_prime(int m) {
    not_prime[0] |= 1 << 0;
    not_prime[0] |= 1 << 1;
    for (int i = 2; i <= m; i ++) {
        if (!(not_prime[i >> 5] >> (i & 31) & 1)) {
            prime[++ prime_cnt] = i;
        }
        for (int j = 1, t; j <= prime_cnt && (t = i * prime[j]) <= m; j ++) {
            not_prime[t >> 5] |= 1u << (t & 31);
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

inline bool is_prime(int p) {
    return !(not_prime[p >> 5] >> (p & 31) & 1);
}

int main() {
    int n = 23;
    int M = 5000000;
    static int comb[30][30];
    for (int i = 0; i <= n; i ++) {
        comb[i][0] = 1;
        comb[i][i] = 1;
        for (int j = 1; j < i; j ++) {
            comb[i][j] = comb[i - 1][j - 1] + comb[i - 1][j];
        }
    }
    init_prime(5000000 * 23);
    
    int x0 = 720720;
    int mx = -1, my = -1, mc = -1;
    for (int x = x0; x <= M; x += x0) {
        for (int y = 1; y <= M; y += 2) {
            int c = 0;
            for (int i = 0; i <= n - 1; i ++) {
                if (is_prime(x * i + y)) {
                    c += comb[n - 1][i];
                }
            }
            if (c > mc) {
                printf("x = %d, y = %d, c = %d\n", x, y, c);
                for (int i = 0; i <= n - 1; i ++) {
                    if (is_prime(x * i + y)) {
                        printf("%d ", i);
                    }
                }
                printf("\n");
                mx = x;
                my = y;
                mc = c;
            }
        }
    }
    return 0;
}