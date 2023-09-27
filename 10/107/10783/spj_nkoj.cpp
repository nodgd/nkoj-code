#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char *rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1000000 +  5;

int solve(int N) {
    if (N <= 3) return 1;
    if (N <= 5) return 2;
    if (N <= 7) return 4;
    if (N <= 8) return 5;
    if (N <= 9) return 6;
    if (N <= 11) return 8;
    if (N <= 12) return 9;

    static char f[MAX_N];
    for (int i = 2; i * 2 <= N; i ++) {
        f[i] = 1;
    }
    for (int i = 2; i * 2 <= N; i ++) {
        for (int j = i << 1; j <= N; j += i) {
            f[j] = 0;
        }
    }
    for (int i = N >> 1, k = 2; i * 3 > N; i --) {
        if (!f[i]) continue;
        if (k) k --;
        else f[i] = 0;
    }
    for (int i = N >> 1; i >= 2; i --) {
        if (!f[i]) continue;
        for (int j = i << 1; j <= N; j += i) {
            f[j] = 1;
        }
    }

    int ans = 0;
    for (int i = 2; i <= N; i ++) {
        ans += f[i];
    }
    return ans;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    int N, Kans, K;
    static bool vis[MAX_N];
    fscanf(fin, "%d", &N);
    fclose(fin);

    Kans = solve(N);

    if (fscanf(fout, "%d", &K) != 1 || K != Kans) {
        quitf(0, "wrong answer, line 1");
    }
    for (int i = 1, x, y = 0; i <= K; i ++) {
        if (fscanf(fout, "%d", &x) != 1 || vis[x] || y && __gcd(x, y) == 1) {
            quitf(0, "wrong answer, line 2");
        }
        vis[y = x] = 1;
    }
    fclose(fout);

    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}