#include <cstdio>
#include <cstdlib>

using namespace std;

const int MAX_N = 200000 + 5;

FILE *fin, *fout, *fans, *fsco, *frep;
int full_score;

int T, N;
char is_prime[MAX_N];
int pn, prime[MAX_N];
int M, vis[MAX_N];

inline int gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}   

int main(int argc, char* argv[]) {
    fin = fopen(argv[1], "r");
    fout = fopen(argv[2], "r");
    fans = fopen(argv[3], "r");
    full_score = atoi(argv[4]);
    fsco = fopen(argv[5], "w");
    frep = fopen(argv[6], "w");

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
            fprintf(fsco, "0\n");
            fprintf(frep, "Output too short!\n");
            return 0;
        }
        if (M != ans) {
            fprintf(fsco, "0\n");
            fprintf(frep, "Find M=%d but expect M=%d while N=%d.\n", M, ans, N);
            return 0;
        }
        for (int i = 1; i <= M; i ++) {
            int x, y;
            if (fscanf(fout, "%d%d", &x, &y) != 2) {
                fprintf(fsco, "0\n");
                fprintf(frep, "Output too short!\n");
                return 0;
            }
            if (x == y || x < 1 || x > N || y < 1 || y > N) {
                fprintf(fsco, "0\n");
                fprintf(frep, "Illegal output x=%d, y=%d while N=%d .\n", x, y, N);
                return 0;
            }
            if (vis[x] == k) {
                fprintf(fsco, "0\n");
                fprintf(frep, "Detected x=%d more than once.\n", x);
                return 0;
            }
            if (vis[y] == k) {
                fprintf(fsco, "0\n");
                fprintf(frep, "Detected y=%d more than once.\n", y);
                return 0;
            }
            vis[x] = vis[y] = k;
            int z = gcd(x, y);
            if (z <= 1) {
                fprintf(fsco, "0\n");
                fprintf(frep, "x=%d, y=%d, gcd=%d.\n", x, y, z);
                return 0;
            }
        }
    }
    fprintf(fsco, "%d\n", full_score);
    fprintf(frep, "ok!\n");
    return 0;
}