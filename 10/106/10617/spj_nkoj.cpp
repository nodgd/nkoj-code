#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 505;
const int S = 1e9;

struct BigInt {
    int n, x[MAX_N];
    void reset(int v) {
        for (int i = 0; i <= n; i ++) x[i] = 0;
        n = 0, x[0] = v;
    }
    void operator *= (int v) {
        long long t = 0;
        for (int i = 0; i <= n || t; i ++) {
            t = 1ll * v * x[i] + t;
            x[i] = t % S;
            t /= S;
            if (n < i) n = i;
        }
    }
    void operator /= (int v) {
        long long t = 0;
        for (int i = n; i >= 0; i --) {
            t = t * S + x[i];
            x[i] = t / v;
            t %= v;
        }
        for (; n && !x[n]; n --);
    }
    int operator % (int v) {
        long long t = 0;
        for (int i = n; i >= 0; i --) {
            t = (t * S + x[i]) % v;
        }
        return t;
    }
    void operator += (const BigInt &v) {
        long long t = 0;
        for (int i = 0; i <= n || i <= v.n || t; i ++) {
            t = t + x[i] + v.x[i];
            x[i] = t % S;
            t /= S;
            if (n < i) n = i;
        }
    }
    bool operator != (const BigInt &v) const {
        if (n != v.n) {
            return true;
        }
        for (int i = 0; i <= n; i ++) {
            if (x[i] != v.x[i]) {
                return true;
            }
        }
        return false;
    }
    void print() const {
        printf("%d", x[n]);
        for (int i = n - 1; i >= 0; i --) {
            printf(" %09d", x[i]);
        }
    }
} A, B, C;

int T, N, a[MAX_N];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        if (fscanf(fout, "%s", buf) != 1) {
            quitf(0, "invalid output, expect Yes or No");
        }
        if (N == 2) {
            if (strcmp(buf, "No") != 0) {
                quitf(0, "wrong answer, expect No");
            }
        } else {
            if (strcmp(buf, "Yes") != 0) {
                quitf(0, "wrong answer, expect Yes");
            }
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &a[i]) != 1) {
                    quitf(0, "invalid output, expect int");
                }
            }
            sort(a + 1, a + 1 + N);
            double s = 0;
            for (int i = 1; i <= N; i ++) {
                if (a[i] < 1 || a[i] > 1e9) {
                    quitf(0, "invalid output, expect [1, 1e9]");
                }
                if (i > 1 && a[i] == a[i - 1]) {
                    quitf(0, "invalid output, expect unique");
                }
                s += 1.0 / a[i];
            }
            s = s >= 1 ? s - 1 : 1 - s;
            if (s > 1e-12) {
                quitf(0, "wrong answer, sum != 1");
            }

            A.reset(0), B.reset(1);
            for (int i = 1; i <= N; i ++) {
                int b = B % a[i];
                int d = __gcd(b, a[i]);
                A *= a[i] / d;
                B *= a[i] / d;
                C = B, C /= a[i];
                A += C;
            }
            
            // printf("tid=%d, A=", tid);
            // A.print();
            // printf(", B=");
            // B.print();
            // printf("\n");

            if (A != B) {
                quitf(0, "wrong answer, sum not equal 1");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "invalid output, extra output");
    }
    quitf(1, "ok");
    return 0;
}