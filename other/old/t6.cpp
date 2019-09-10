#include <bits/stdc++.h>

using namespace std;

namespace A1 {
    //数字金字塔
    const int MAX_N = 1000 + 5;
    int n, a[MAX_N][MAX_N], f[MAX_N][MAX_N];
    
    int main() {
        scanf("%d", &n);
        for (int i = 1; i <= n; i ++) {
            for (int j = 1; j <= i; j ++) {
                scanf("%d", &a[i][j]);
            }
        }
        f[1][1] = a[1][1];
        for (int i = 2; i <= n; i ++) {
            f[i][1] = f[i - 1][1] + a[i][1];
            f[i][i] = f[i - 1][i - 1] + a[i][i];
            for (int j = 1; j <= i; j ++) {
                f[i][j] = max(f[i - 1][j - 1], f[i - 1][j]) + a[i][j];
            }
        }
        int ans = -999999999;
        for (int j = 1; j <= n; j ++) {
            ans = max(ans, f[n][j]);
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace A2 {
    const int MAX_N = 1000 + 5;
    int n, a[MAX_N][MAX_N], f[MAX_N][MAX_N];

    int main() {
        scanf("%d", &n);
        for (int i = 1; i <= n; i ++) {
            for (int j = 1; j <= i; j ++) {
                scanf("%d", &a[i][j]);
            }
        }
        for (int j = 1; j <= n; j ++) {
            f[n][j] = a[n][j];
        }
        for (int i = n - 1; i >= 1; i --) {
            for (int j = 1; j <= i; j ++) {
                f[i][j] = max(f[i + 1][j], f[i + 1][j + 1]) + a[i][j];
            }
        }
        printf("%d\n", f[1][1]);
        return 0;
    }
}

namespace A3 {
    const int MAX_N = 1000 + 5;
    int n, a[MAX_N], f[MAX_N];

    int main() {
        scanf("%d%d", &n, &f[1]);
        for (int i = 2; i <= n; i ++) {
            for (int j = 1; j <= i; j ++) {
                scanf("%d", &a[j]);
            }
            f[i] = f[i - 1] + a[i];
            for (int j = i - 1; j >= 2; j --) {
                f[j] = max(f[j - 1], f[j]) + a[j];
            }
            f[1] = f[1] + a[1];
        }
        int ans = -999999999;
        for (int j = 1; j <= n; j ++) {
            ans = max(ans, f[j]);
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace B1 {
    //最大连续和
    const int MAX_N = 100000 + 5;
    int n, a[MAX_N], s[MAX_N], t[MAX_N];

    int main() {
        scanf("%d", &n);
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        s[0] = 0;
        t[0] = 999999999;
        for (int i = 1; i <= n; i ++) {
            s[i] = s[i - 1] + a[i];
            t[i] = min(t[i - 1], s[i]);
        }
        int ans = -999999999;
        for (int i = 1; i <= n; i ++) {
            ans = max(ans, s[i] - t[i - 1]);
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace B2 {
    const int MAX_N = 100000 + 5;
    int n, a[MAX_N], f[MAX_N];

    int main() {
        scanf("%d", &n);
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        f[1] = a[1];
        int ans = a[1];
        for (int i = 1; i <= n; i ++) {
            f[i] = max(f[i - 1], 0) + a[i];
            ans = max(ans, f[i]);
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace B3 {
    const int MAX_N = 100000 + 5;
    int n, a, f;

    int main() {
        scanf("%d", &n);
        scanf("%d", f);
        int ans = f;
        for (int i = 2; i <= n; i ++) {
            scanf("%d", &a);
            f = max(f, 0) + a;
            ans = max(ans, f);
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace C1 {
    //最长公共子串
    const int MAX_N = 500 + 5;
    int n, m, a[MAX_N], b[MAX_N];
    int f[MAX_N][MAX_N];
    
    int main() {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &b[j]);
        }
        int ans = 0;
        for (int i = 1; i <= n; i ++) {
            for (int j = 1; j <= m; j ++) {
                f[i][j] = a[i] == b[j] ? f[i - 1][j - 1] + 1 : 0;
                ans = ans < f[i][j] ? f[i][j] : ans;
            }
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace C2 {
    const int MAX_N = 500 + 5;
    int n, m, a[MAX_N], b[MAX_N];
    int f[MAX_N];
    
    int main() {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &b[j]);
        }
        int ans = 0;
        for (int i = 1; i <= n; i ++) {
            for (int j = m; j >= 1; j --) {
                f[j] = a[i] == b[j] ? f[j - 1] + 1 : 0;
                ans = ans < f[j] ? f[j] : ans;
            }
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace D1 {
    //最长公共子序列
    const int MAX_N = 500 + 5;
    int n, m, a[MAX_N], b[MAX_N];
    int f[MAX_N][MAX_N];
    
    int main() {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &b[j]);
        }
        for (int i = 1; i <= n; i ++) {
            for (int j = 1; j <= m; j ++) {
                if (a[i] == b[j]) {
                    f[i][j] = f[i - 1][j - 1] + 1;
                } else {
                    f[i][j] = max(f[i - 1][j], f[i][j - 1]);
                }
            }
        }
        printf("%d\n", f[n][m]);
        return 0;
    }
}

namespace D2 {
    //最长公共子序列
    const int MAX_N = 500 + 5;
    int n, m, a[MAX_N], b[MAX_N];
    int f[MAX_N];
    
    int main() {
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &b[j]);
        }
        for (int i = 1; i <= n; i ++) {
            for (int j = m; j >= 1; j --) {
                if (a[i] == b[j]) {
                    f[j] = f[j - 1] + 1;
                }
            }
            for (int j = 1; j <= m; j ++) {
                if (a[i] != b[j]) {
                    f[j] = max(f[j], f[j - 1]);
                }
            }
        }
        printf("%d\n", f[m]);
        return 0;
    }
}

namespace E1 {
    //最长上升公共子序列
    const int MAX_N = 500 + 5;
    int n, m, a[MAX_N], b[MAX_N];
    int f[MAX_N][MAX_N], mf[MAX_N][MAX_N];

    int main() {
        scanf("%d", &n);
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        scanf("%d", &m);
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &b[j]);
        }
        int ans = -999999999;
        for (int i = 1; i <= n; i ++) {
            for (int j = 1; j <= m; j ++) {
                f[i][j] = f[i][j - 1];
                if (a[i] == b[j] && f[i][j] < mf[i - 1][j - 1] + 1) {
                    f[i][j] = mf[i - 1][j - 1] + 1;
                }
                mf[i][j] = mf[i - 1][j];
                if (a[i] < b[j + 1] && mf[i][j] < f[i][j]) {
                    mf[i][j] = f[i][j];
                }
                ans = max(ans, f[i][j]);
            }
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace E2 {
    const int MAX_N = 500 + 5;
    int n, m, a[MAX_N], b[MAX_N];
    int f[MAX_N], mf;

    int main() {
        scanf("%d", &n);
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        scanf("%d", &m);
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &b[j]);
        }
        int ans = -999999999;
        for (int j = 1; j <= m; j ++) {
            mf = 0;
            for (int i = 1; i <= n; i ++) {
                if (a[i] == b[j]) {
                    f[i] = mf + 1;
                }
                if (a[i] < b[j] && mf < f[i]) {
                    mf = f[i];
                }
                ans = max(ans, f[i]);
            }
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace F1 {
    //nlogn最长上升子序列
    const int MAX_N = 100000 + 5;
    int n, a[MAX_N], f[MAX_N], g[MAX_N];

    int main() {
        scanf("%d", &n);
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
        }
        int m = 0;
        g[0] = -999999999;
        for (int i = 1; i <= n; i ++) {
            int x = lower_bound(g, g + m + 1, a[i]) - g;
            //f[i] = x;
            m = m < x ? x : m;
            g[x] = a[i];
        }
        printf("%d\n", m);
        return 0;
    }
}

namespace G1 {
    //合并石子
    const int MAX_N = 100 + 5;
    int n, a[MAX_N], s[MAX_N];
    int f[MAX_N][MAX_N];
    int main() {
        scanf("%d", &n);
        s[0] = 0;
        for (int i = 1; i <= n; i ++) {
            scanf("%d", &a[i]);
            s[i] = s[i - 1] + a[i];
            f[i][1] = 0;
        }
        for (int j = 2; j <= n; j ++) {
            for (int i = 1; i + j - 1 <= n; i ++) {
                int t = 999999999;
                for (int k = 1; k <= j - 1; k ++) {
                    if (t > f[i][k] + f[i + k][j - k]) {
                        t = f[i][k] + f[i + k][j - k];
                    }
                }
                f[i][j] = s[i + j - 1] - s[i - 1] + t;
            }
        }
        printf("%d\n", f[1][n]);
        return 0;
    }
}

namespace H1 {
    //背包1
    int N, T, v;
    bool f[5000 + 5];
    int main() {
        scanf("%d%d", &T, &N);
        f[0] = true;
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &v);
            for (int j = T; j >= 1; j --) {
                f[j] = f[j] || f[j - v];
            }
        }
        for (int j = T; j >= 0; j --) {
            if (f[j]) {
                printf("%d\n", T - j);
                break;
            }
        }
        return 0;
    }
}

namespace H3 {
    //背包3
    int N, T, v[1000 + 5], w[1000 + 5], f[5000 + 5];
    int main() {
        scanf("%d%d", &T, &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &v[i]);
        }
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &w[i]);
        }
        //初值f[0..T] = 0
        for (int i = 1; i <= N; i ++) {
            for (int j = T; j >= v[i]; j --) {
                f[j] = max(f[j], f[j - v[i]] + w[i]);
            }
        }
        printf("%d\n", f[T]);
        return 0;
    }
}

namespace H5 {
    //背包5
    const int MAX_N = 200 + 5;
    const int MAX_T = 500 + 5;
    int N, T1, T2;
    int v[MAX_N], w[MAX_N];
    int f[MAX_T][MAX_T];
    int main() {
        scanf("%d%d%d", &N, &T1, &T2);
        for (int i = 1; i <= N; i ++) {
            scanf("%d%d", &v[i], &w[i]);
        }
        //初值f[0..T1][0..T2] = 0
        for (int i = 1; i <= N; i ++) {
            for (int j1 = T1; j1 >= 0; j1 --) {
                for (int j2 = T2; j2 >= 0; j2 --) {
                    if (j1 >= v[i] && f[j1][j2] < f[j1 - v[i]][j2] + w[i]) {
                        f[j1][j2] = f[j1 - v[i]][j2] + w[i];
                    }
                    if (j2 >= v[i] && f[j1][j2] < f[j1][j2 - v[i]] + w[i]) {
                        f[j1][j2] = f[j1][j2 - v[i]] + w[i];
                    }
                }
            }
        }
        printf("%d\n", f[T1][T2]);
        return 0;
    }
}

namespace H6 {
    //背包6
    const int MAX_N = 200 + 5;
    const int MAX_T = 5000 + 5;
    const int MAX_K = 50 + 5;
    int N, K, T;
    int v[MAX_N], w[MAX_N];
    int f[MAX_T][MAX_K], fa[MAX_K], fb[MAX_K];
    int main() {
        scanf("%d%d%d", &K, &T, &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d%d", &v[i], &w[i]);
        }
        for (int j = 0; j <= T; j ++) {
            for (int k = 1; k <= K; k ++) {
                f[j][k] = -999999999;
            }
        }
        f[0][1] = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = T; j >= v[i]; j --) {
                //f[j][1..K] = 归并 f[j][1..K] 和 f[j-v[i]][1..K] + w[i]
                for (int k = 1; k <= K; k ++) {
                    fa[k] = f[j][k];
                    fb[k] = f[j - v[i]][k] + w[i];
                }
                for (int k = 1, ka = 1, kb = 1; k <= K; ) {
                    if (fa[ka] >= fb[kb]) {
                        f[j][k ++] = fa[ka ++];
                    } else {
                        f[j][k ++] = fb[kb ++];
                    }
                }
            }
        }
        for (int k = 1; k <= K; k ++) {
            printf("%d\n", f[T][k]);
        }
        return 0;
    }
}

int main() {
    H6::main();
}
