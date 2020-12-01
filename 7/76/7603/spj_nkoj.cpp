#include <cstdio>
#include <cstdlib>

using namespace std;

const int MAX_N = 200000 + 5;

FILE *fin, *fout;

int T, N;
char is_prime[MAX_N];
int pn, prime[MAX_N];
int M, vis[MAX_N];

inline int gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}   

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    N = 200000;
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1; j <= pn && i * prime[j] <= N; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }

    fscanf(fin, "%d", &T);
    for (int k = 1; k <= T; k ++) {
        fscanf(fin, "%d", &N);

        int ans = N - 1;
        for (int i = 1; i <= pn && prime[i] <= N; i ++) {
            if (prime[i] * 2 > N) {
                ans --;
            }
        }
        ans >>= 1;

        if (fscanf(fout, "%d", &M) != 1) {
            printf("0\n");
            return 0;
        }
        if (M != ans) {
            printf("0\n");
            return 0;
        }
        for (int i = 1; i <= M; i ++) {
            int x, y;
            if (fscanf(fout, "%d%d", &x, &y) != 2) {
                printf("0\n");
                return 0;
            }
            if (x == y || x < 1 || x > N || y < 1 || y > N) {
                printf("0\n");
                return 0;
            }
            if (vis[x] == k) {
                printf("0\n");
                return 0;
            }
            if (vis[y] == k) {
                printf("0\n");
                return 0;
            }
            vis[x] = vis[y] = k;
            int z = gcd(x, y);
            if (z <= 1) {
                printf("0\n");
                return 0;
            }
        }
    }
    printf("1\n");
    return 0;
}