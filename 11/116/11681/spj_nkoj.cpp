#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 5000 + 5;

int N, d[MAX_N];
i64 S, a[MAX_N];

namespace std_by_liyixi {
    typedef long long LL;
    const int N = 5005;
    const LL INF = 0x3f3f3f3f3f3f3f3f;
    int n;
    LL s, d[N];
    pair<int, int> x[N];
    LL f[N][N];
    int pre[N][N];
    LL a[N];
    int main()
    {
        // scanf("%d%lld", &n, &s);
        n = ::N;
        s = ::S;
        for(int i = 1; i < n; i ++ )
        {
            // scanf("%lld", &d[i]);
            d[i] = ::d[i];
            x[i] = {d[i], i};
        }
        sort(x + 1, x + n), x[0].second = n;
        for(int i = 0; i < n; i ++ ) d[i] = x[i].first;
        memset(f, 0x3f, sizeof f);
        for(int i = n - 1; i >= 0; i -- )
        {
            memcpy(f[i], f[i + 1], sizeof f[i]);
            LL s = 0;
            for(int j = 0; j < i; j ++ ) s += d[i] - d[j];
            for(int j = i + 1; j < n; j ++ ) s += d[i] + d[j];
            int t = s % n;
            if(s < f[i][t]) f[i][t] = s, pre[i][t] = -1;
            t = d[i] * 2 % n;
            for(int j = 0, k = t; j < n; ++ j, ( ++ k) == n && (k = 0))
                if(f[i][k] > f[i + 1][j] + d[i] * 2)
                {
                    f[i][k] = f[i + 1][j] + d[i] * 2;
                    pre[i][k] = 1;
                }
        }
        return f[0][s % n] > s ? -1 : 0;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%lld", &N, &S);
    for (int i = 1; i < N; i ++) {
        fscanf(fin, "%d", &d[i]);
    }
    int Ans = std_by_liyixi::main();

    if (Ans == -1) {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "-1")) {
            quitf(0, "wrong answer, expect '-1'");
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%lld", &a[i]) != 1 || a[i] < 0 || a[i] > S) {
                quitf(0, "wrong answer, read a[i] failed");
            }
            S -= a[i];
        }
        if (S != 0) {
            quitf(0, "wrong answer, sum(a[i]) != S");
        }
        for (int i = 1; i < N; i ++) {
            if (abs(a[N] - a[i]) != d[i]) {
                quitf(0, "wrong answer, abs(a[N] - a[i]) != d[i]");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}