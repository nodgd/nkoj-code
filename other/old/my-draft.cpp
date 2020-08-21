#include <stdio.h>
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

    int main2() {
        int a, b;
        cin >> a >> b;
        a = abs(a);
        b = abs(b);
        cout << min(a, b);
        return 0;
    }

    int main3() {
        int a, b;
        cin >> a >> b;
        cout << min(abs(a), abs(b));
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


    void func(int a, int b, int c) {
        cout << a << b << c << endl;
    }
    int main2() {
        int x = 5;
        func(x ++, ++ x, x ++);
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

namespace A4 {
    //斐波那契
    //递归+记忆化
    int f[100];
    int fib(int n) {
        if (n <= 2) return 1;
        if (f[n]) return f[n];
        return f[n] = fib(n - 1) + fib(n - 2);
    }
}

namespace A5 {
    //斐波那契
    //递推
    int f[100];
    void init_fib() {
        f[1] = f[2] = 1;
        for (int i = 3; i < 100; i ++) {
            f[i] = f[i - 1] + f[i - 2];
        }
    }
}

namespace A6 {
    //何老板爬楼梯
    //递归+记忆化
    int ans[100];
    int climb(int n) {
        if (n < 0) return 0;
        if (n <= 1) return 1;
        if (ans[n]) return ans[n];
        return ans[n] = climb(n - 1) + climb(n - 2) + climb(n - 3) + climb(n - 4);
    }
}

namespace A7 {
    //何老板爬楼梯
    //递推
    int ans[100];
    int climb(int n) {
        ans[0] = 1;
        ans[1] = 1;
        ans[2] = 2;
        ans[3] = 4;
        for (int i = 4; i <= n; i ++) {
            ans[i] = ans[i - 1] + ans[i - 2] + ans[i - 3] + ans[i - 4];
        }
        return ans[n];
    }
}

namespace A8 {
    //数组归并
    int n1, a[100], n2, b[100], n3, c[200];
    void merge() {
        for (int i = 1, j = 1, k = 1; i <= n1 || j <= n2; ) {
            if (i <= n1 && (j > n2 || a[i] <= a[j])) {
                c[k ++] = a[i ++];
            } else {
                c[k ++] = b[j ++];
            }
        }
        n3 = n1 + n2;
    }

    int n = 0, m = 0;
    void merge_() {
        for (int i = 1, j = 1, k = 1; i <= n || j <= m; ) {  
            // a数组有数据 && ( b数组空了 || a[i]小 )
            if (i <= n && (j > m || a[i] <= b[j])) {
                c[k ++] = a[i ++];
            } else {
                c[k ++] = b[j ++];
            }
        }
    }

    int aa[1000];   //临时数组
    void merge_sort(int l, int r) {
        if (l == r) {
            return;
        }
        int mid = (l + r) / 2;
        merge_sort(l, mid);
        merge_sort(mid + 1, r);
        //a[l .. mid]  和  a[mid + 1 .. r] 归并到 aa[l .. r]
        for (int i = l, j = mid + 1, k = l; i <= mid || j <= r; ) {
            //前一段有数据 && ( 后一段空了 || a[i]小 )
            if (i <= mid && (j > r || a[i] <= a[j])) {
                aa[k ++] = a[i ++];
            } else {
                aa[k ++] = a[j ++];
            }
        }
        //还要把数据复制回去
        for (int i = l; i <= r; i ++) {
            a[i] = aa[i];
        }
    }


    void merge_sort2(int l, int r) {
        if (l == r) {
            return;
        }

        //递归的排序
        int mid = (l + r) / 2;
        merge_sort2(l, mid);
        merge_sort2(mid + 1, r);

        //数组归并
        for (int i = l, j = mid + 1, k = l; i <= mid || j <= r;) {
            if (i <= mid && (j > r || a[i] <= a[j])) {
                c[k ++] = a[i ++];
            } else {
                c[k ++] = b[j ++];
            }
        }
        //复制回到a数组
        for (int i = l; i <= r; i ++) {
            a[i] = c[i];
        }
    }

    //勇者斗恶龙
    int main() {
        int ans = 0;
        for (int i = 1, j = 1; i <= n; i ++) {
            for (; j <= m && a[i] > b[j]; j ++);
            if (j > m) {
                printf("No\n");
            } else {
                ans += b[j ++];
            }
        }
        printf("%d\n", ans);
        return 0;
    }

    long long ans = 0;
    void merge_sort3(int l, int r) {
        if (l == r) {
            return;
        }
        int mid = l + r >> 1;
        merge_sort3(l, mid);
        merge_sort3(mid + 1, r);
        for (int i = l, j = mid + 1, k = l; i <= mid || j <= r; ) {
            if (i <= mid && (j > r || a[i] <= a[j])) {
                ans += j - mid - 1;
                aa[k ++] = a[i ++];
            } else {
                aa[k ++] = a[j ++];
            }
        }
        for (int i = l; i <= r; i ++) {
            a[i] = aa[i];
        }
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

namespace I1 {
    //Dijkstra - NKOJ1120 - 最短路默写
    const int INF = 999999999;
    const int MAX_N = 100 + 5;
    int N, M, A, B;
    int edge[MAX_N][MAX_N];
    int dis[MAX_N];
    bool mark[MAX_N];
    int main() {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                edge[i][j] = INF;
            }
        }
        for (int i = 1; i <= M; i ++) {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            if (edge[x][y] > z) {
                edge[x][y] = z;
                edge[y][x] = z;
            }
        }
        scanf("%d%d", &A, &B);
        for (int i = 1; i <= N; i ++) {
            dis[i] = INF;
            mark[i] = false;
        }
        dis[A] = 0;
        for (int i = 1; i <= N; i ++) {
            int k = -1;
            for (int j = 1; j <= N; j ++) {
                if (!mark[j] && (k == -1 || dis[j] < dis[k])) {
                    k = j;
                }
            }
            mark[k] = true;
            if (k == B) {
                break;
            }
            for (int j = 1; j <= N; j ++) {
                dis[j] = min(dis[j], dis[k] + edge[k][j]);
            }
        }
        printf("%d\n", dis[B]);
        return 0;
    }
}

namespace I2 {
    //Dijkstra - NKOJ3639 - 最短路默写2
    const long long INF = 999999999999999999ll;
    const int MAX_N = 400000 + 5;
    const int MAX_M = 4000000 + 5;
    int N, M, A, B;

    struct Edge {
        int x, y, z, next;
    } e[MAX_M];
    int elast[MAX_N];

    struct PQNode {
        int u;
        long long dis;
        PQNode(int u_, long long dis_) {
            u = u_;
            dis = dis_;
        }
    };
    bool operator < (PQNode a, PQNode b) {
        return a.dis > b.dis;
    }

    long long dis[MAX_N];
    bool mark[MAX_N];
    int main() {
        scanf("%d%d", &N, &M);
        for (int i = 1, j = 1; i <= M; i ++) {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            e[j].x = x;
            e[j].y = y;
            e[j].z = z;
            e[j].next = elast[x];
            elast[x] = j ++;
            e[j].x = y;
            e[j].y = x;
            e[j].z = z;
            e[j].next = elast[y];
            elast[y] = j ++;
        }
        scanf("%d%d", &A, &B);
        for (int i = 1; i <= N; i ++) {
            dis[i] = INF;
            mark[i] = false;
        }
        dis[A] = 0;
        priority_queue<PQNode> pq;
        pq.push(PQNode(A, 0));
        while (!pq.empty()) {
            int u = pq.top().u;
            pq.pop();
            if (mark[u]) {
                continue;
            }
            if (u == B) {
                break;
            }
            mark[u] = true;
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (dis[v] > dis[u] + e[j].z) {
                    dis[v] = dis[u] + e[j].z;
                    pq.push(PQNode(v, dis[v]));
                }
            }
        }
        printf("%lld\n", dis[B]);
        return 0;
    }
}

namespace I3 {
    #include <queue>
    int main() {
        priority_queue<int> pq;     //大根堆
        // priority_queue<int, vector<int>, greater<int>> pq;  //小根堆要复杂些，背下来！
        pq.push(2);                 //插入一个2
        pq.push(3);                 //插入一个3
        cout << pq.top() << endl;   //大：输出3         小：输出2
        pq.push(6);                 //插入一个6
        cout << pq.size() << endl;  //大：输出3         小：输出3
        cout << pq.top() << endl;   //大：输出6         小：输出2
        pq.pop();                   //删除6
        pq.pop();                   //删除3
        cout << pq.top() << endl;   //大：输出2         小：输出6
        return 0;
    }
}

namespace I4 {
    int n, heap[233];
    //小根堆，向上调整
    void shift_up(int i) {
        int t = heap[i], j = i >> 1;
        while (j >= 1) {
            if (t < heap[j]) {
                heap[i] = heap[j];
                i = j;
                j = i >> 1;
            } else {
                break;
            }
        }
        heap[i] = t;
    }
    //小根堆，向下调整
    void shift_down(int i) {
        int t = heap[i], j = i << 1;
        while (j <= n) {
            if (j < n && heap[j] > heap[j + 1]) {
                j ++;
            }
            if (t > heap[j]) {
                heap[i] = heap[j];
                i = j;
                j = i << 1;
            } else {
                break;
            }
        }
        heap[i] = t;
    }
    int main() {
        //建堆
        for (int i = n >> 1; i >= 1; i --) {
            shift_down(i);
        }
        //插入666
        heap[++ n] = 666;
        shift_up(n);
        //删除堆顶
        heap[1] = heap[n --];
        shift_down(1);
        return 0;
    }
}

namespace J1 {
    //并查集
    int fath[100000 + 5];
    int get_father(int i) {
        return i == fath[i] ? i : fath[i] = get_father(fath[i]);
    }
    int main() {

        return 0;
    }
}

namespace J2 {
    //带权并查集
    int fath[100000 + 5], dis[100000 + 5], size[100000 + 5];
    int get_father(int i) {
        if (fath[i] == i) {
            return i;
        } else {
            int j = get_father(fath[i]);
            dis[i] += dis[fath[i]];
            return fath[i] = j;
        }
    }
    void follow(int i, int j) {
        i = get_father(i);
        j = get_father(j);
        if (i != j) {
            fath[i] = j;
            dis[i] = size[j];
            size[j] += size[i];
        }
    }

    int main() {

        return 0;
    }
}

namespace K1 {
    //迭代器
    void run_vector() {
        vector<pair<int,int>> v;                //声明容器
        v.push_back(make_pair(1,10));
        v.push_back(make_pair(2,20));
        v.push_back(make_pair(3,30));
        vector<pair<int,int>>::iterator it;     //声明迭代器
        it = v.begin();                         //迭代器it指向v[0]
        *it = make_pair(4, 40);                 //改变v[0]的值
        it->first = 5;                          //改变v[0].first的值
        it->second = 50;                        //改变v[0].second的值
        it ++;                                  //it指向v[1]
        -- it;                                  //it指向v[0]
        for (it = v.begin(); it != v.end(); it ++) {    //遍历v
            printf("(%d,%d)", it->first, it->second);
        }
    }

    void run_string() {
        string s = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        string::iterator it1 = s.begin() + 10;
        string::iterator it2 = s.end() - 5;
        printf("%c %c\n", *it1, *it2);          //输出“K V”
        printf("%d\n", it1 < it2);              //输出“1”
        it1 += 16;                              //刚好加爆了
        printf("%d\n", it1 == s.end());         //输出“1”
        it1 += 1666;                            //彻底加爆了
        printf("%c\n", *it1);                   //理论上应该RuntimeError
    }

    void run_set() {
        set<int> s;
        s.insert(5);        //插入5
        s.insert(10);       //插入10
        s.insert(2);        //插入2
        s.insert(7);        //插入7，此时s里面是{2,5,7,10}
        s.insert(7);        //再次插入7，无效操作
        printf("%u\n", s.size());   //输出4
        s.erase(5);         //删除5，此时s里面是{2,7,10}
        s.erase(6);         //删除6，无效操作
        printf("%u\n", s.size());   //输出3
        printf("%d\n", s.count(5)); //输出0
        printf("%d\n", s.count(6)); //输出0
        printf("%d\n", s.count(10));//输出1
        set<int> s2 = s;    //s2里面也是{2,7,10}
        s.clear();          //将s清空
        s.swap(s2);         //交换s和s2里面的内容，这样写是
                            //O(1)时间复杂度，比swap(s,s2)快得多


        //此时s里面是{2,7,10}
        set<int>::iterator it;
        for (it = s.begin(); it != s.end(); it ++) {    //遍历s，输出“2 7 10 \n”
            printf("%d ", *it);
        }
        printf("\n");
        it = s.find(7);             //找=7的数，返回7的迭代器
        it = s.find(5);             //找=5的数，找不到时返回s.end()
        it = s.lower_bound(3);      //找第一个>=3的数，返回7的迭代器
        it = s.upper_bound(7);      //找第一个>7的数，返回10的迭代器
        s.erase(it);                //删除it指向的数据，此时s里面是{2,7}，且it迭代器失效
        printf("%d\n", *it);        //失效的迭代器，理论上应该RuntimeError
        printf("%d\n", *s.end());   //无效的迭代器，理论上应该RuntimeError
        it = -- s.end();            //it指向末尾元素7
        printf("%d\n", *it);        //输出7
    }

    void run_map() {
        map<double, string> m;
        m[5] = "##5";           //5映射"##5"
        m[-1] = "$$-1";         //-1映射"$$-1"
        m[999] = "&&999";       //999映射"&&999"
        printf("%d\n", m.size());       //输出3
        printf("%d\n", m.count(5));     //输出1
        cout << m[-1] << endl;           //输出“$$-1”
        m.erase(5);             //删除5的映射关系
        printf("%d\n", m.size());       //输出2
        m.insert(make_pair(1, "@@1"));  //另一种插入方式
        
        map<double, string> m2 = m;     //复制一份
        m.clear();                      //清空
        m2.swap(m);                     //高效的交换数据写法

        //此时m里面是{-1:"$$-1", 1:"@@1", 999:"&&999"}
        map<double, string>::iterator it;
        for (it = m.begin(); it != m.end(); it ++) {
            cout << it->first << ":" << it->second << ", ";
        }   //遍历m，输出所有对应关系“-1:$$-1, 1:@@1, 999:&&999, \n”
        printf("\n");
        it = m.find(5);     //找不到，返回m.end()
        it = m.find(1);     //找得到，返回1的迭代器
        cout << it->first << ":" << it->second << endl; //输出“1:@@1”
        it = m.lower_bound(-1); //返回-1的迭代器
        it = m.upper_bound(-1); //返回1的迭代器
        m.erase(it);        //删除-1的映射关系，此时m里面是{-1:"$$-1", 999:"&&999"}
        cout << (-- m.end())->second << endl;   //输出“&&999”
    }

    int main() {
        run_map();
        return 0;
    }
}

namespace L1 {
    //kruscal
    
    //用结构体存边，便于排序
    struct Edge {
        int x, y, z;
    };
    bool operator < (Edge a, Edge b) {
        return a.z < b.z;
    }
    Edge e[500000 + 5];

    //并查集
    int fath[100000 + 5];
    int get_fath(int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    }

    int n, m;

    int main() {
        //读入数据
        //初始化并查集
        sort(e + 1, e + 1 + m);
        int ans = 0;
        for (int i = 1, cnt = 0; i <= m && cnt < n - 1; i ++) {
            //考虑第i条边e[i]，已选cnt条边
            int x = get_fath(e[i].x);
            int y = get_fath(e[i].y);
            if (x != y) {
                cnt ++;
                ans += e[i].z;
                fath[x] = y;
            }
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace M1 {
    //Sparse Table
    const int MAX_N = 100000 + 5;
    const int MAX_K = 17;
    int N, K, M;
    int f[MAX_N][MAX_K];
    int main() {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &f[i][0]);
        }
        K = log2(N);
        for (int j = 1, i; j <= K; j ++) {
            for (i = 1; i <= N - (1 << j - 1); i ++) {
                f[i][j] = max(f[i][j - 1], f[i + (1 << j - 1)][j - 1]);
            }
            for ( ; i <= N; i ++) {
                f[i][j] = f[i][j - 1];  
            }
        }
        scanf("%d", &M);
        for (int i = 1; i <= M; i ++) {
            int l, r;
            scanf("%d%d", &l, &r);
            int j = log2(r - l + 1);
            int ans = max(f[l][j], f[r - (1 << j) + 1][j]);
            printf("%d\n", ans);
        }
        return 0;
    }
}

namespace M2 {
    //暴力LCA
    const int MAX_N = 100000 + 5;
    const int MAX_K = 17;
    int N, K;
    int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    int fath[MAX_N], depth[MAX_N];
    void dfs(int u, int fa) {
        fath[u] = fa;
        depth[u] = depth[fa] + 1;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dfs(v, u);
            }
        }
    }
    int get_lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        while (depth[u] != depth[v]) u = fath[u];
        while (u != v) u = fath[u], v = fath[v];
        return u;
    }
    int main() {
        return 0;
    }
}
namespace M3 {
    //倍增LCA
    const int MAX_N = 100000 + 5;
    const int MAX_K = 17;
    int N, K;
    int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    int depth[MAX_N], f[MAX_N][MAX_K];
    void dfs(int u, int fa) {
        depth[u] = depth[fa] + 1;
        f[u][0] = fa;
        for (int j = 1; ; j ++) {
            f[u][j] = f[f[u][j - 1]][j - 1];
            if (f[u][j] == 0) {
                K = max(K, j - 1);
                break;
            }
        }
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dfs(v, u);
            }
        }
    }
    int get_lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        for (int j = K; j >= 0; j --) 
            if (depth[f[u][j]] >= depth[v])
                u = f[u][j];
        if (u == v) return u;
        for (int j = K; j >= 0; j --)
            if (f[u][j] != f[v][j]) 
                u = f[u][j], v = f[v][j];
        return f[u][0];
    }

    int main() {
        scanf("%d", &N);
        for (int i = 1, j = 1; i < N; i ++) {
            int x, y;
            scanf("%d%d", &x, &y);
            ey[j] = y;
            enext[j] = elast[x];
            elast[x] = j ++;
            ey[j] = x;
            enext[j] = elast[y];
            elast[y] = j ++;
        }
        K = log2(N);
        dfs(1, 0);
        return 0;
    }
}

namespace N1 {
    //状压DP：传球游戏
    const int MAX_N = 16 + 5;
    const int MAX_2N = 1 << 16 | 5;
    const int INF = 999999999;
    int N, cost[MAX_N][MAX_N];
    int f[MAX_2N][MAX_N];
    int main() {
        scanf("%d", &N);
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                scanf("%d", &cost[i][j]);
            }
        }
        for (int S = 0; S < 1 << N; S ++) {
            for (int i = 0; i < N; i ++) {
                f[S][i] = INF;
            }
        }
        for (int i = 0; i < N; i ++) {
            f[1 << i][i] = 0;
        }
        for (int S = 2; S < 1 << N; S ++) {
            for (int i = 0; i < N; i ++) {
                if (S >> i & 1) {
                    for (int j = 0; j < N; j ++)
                    if (i != j && (S >> j & 1)) {
                        f[S][i] = min(f[S][i], f[S ^ 1 << i][j] + cost[j][i]);
                    }
                }
            }
        }
        int ans = INF;
        for (int i = 0; i < N; i ++) {
            ans = min(ans, f[(1 << N) - 1][i]);
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace N2 {
    //状压：枚举子集
    int main() {
        int S = 0x66;
        int k = log2(S);

        for (int T = S; T; T = T - 1 & S) { }

        for (int T = S - 1 & S; T != S; T = T - 1 & S) { }

        for (int T = S - 1 & S; T; T = T - 1 & S) { }

        return 0;
    }
}

namespace N3 {
    //状压NKOJ 4751
    const int MAX_2N = 1 << 16 | 5;
    int N, W;
    int w[MAX_2N], t[MAX_2N], f[MAX_2N];
    int main() {
        scanf("%d%d", &W, &N);
        for (int i = 0; i < N; i ++) {
            scanf("%d%d", &t[1 << i], &w[1 << i]);
            f[1 << i] = t[1 << i];
        }
        for (int S = 1; S < 1 << N; S ++) {
            if (S & S - 1) {
                t[S] = max(t[S & S - 1], t[S & -S]);
                w[S] = w[S & S - 1] + w[S & -S];
                if (w[S] <= W) {
                    f[S] = t[S];
                } else {
                    f[S] = 999999999;
                    for (int T = S - 1 & S; T; T = T - 1 & S) 
                        if (w[T] <= W && f[S] > f[S ^ T] + t[T])  {
                            f[S] = f[S ^ T] + t[T];
                        }
                }
            }
        }
        printf("%d\n", f[(1 << N) - 1]);
        return 0;
    }
}

namespace O1 {
    //选课
    const int MAX_N = 200;
    int N, M;
    int ls[MAX_N], rs[MAX_N], size[MAX_N], score[MAX_N];
    int f[MAX_N][MAX_N];
    void dp(int u) {
        if (ls[u]) dp(ls[u]);
        if (rs[u]) dp(rs[u]);
        size[u] = size[ls[u]] + size[rs[u]] + 1;
        for (int k = 1; k <= M && k <= size[u]; k ++) {
            int i1 = max(0, k - 1 - size[rs[u]]);
            int i2 = min(k - 1, size[ls[u]]);
            for (int i = i1; i <= i2; i ++) {
                f[u][k] = max(f[u][k], f[ls[u]][i] + f[rs[u]][k - 1 - i] + score[u]);
            }
        }
    }
    int main() {
        

        return 0;
    }
}

namespace O2 {
    //选课2.0s
    const int MAX_N = 300 + 5;
    int N, M;
    int a[MAX_N], bro[MAX_N], son[MAX_N];
    int size[MAX_N], f[MAX_N][MAX_N];
    void dp(int u) {
        if (son[u]) dp(son[u]);
        if (bro[u]) dp(bro[u]);
        int s = son[u], b = bro[u];
        size[u] = size[s] + size[b] + 1;
        for (int k = 1; k <= M && k <= size[u]; k ++) {
            f[u][k] = f[b][k];
            for (int i = max(1, k - size[b]); i <= k && i <= size[s] + 1; i ++) {
                if (f[u][k] < f[s][i - 1] + f[b][k - i] + a[u]) {
                    f[u][k] = f[s][i - 1] + f[b][k - i] + a[u];
                }
            }
        }
    }
    int main() {
        scanf("%d%d", &N, &M);
        N ++; M ++;
        for (int i = 1, fa; i < N; i ++) {
            scanf("%d%d", &fa, &a[i]);
            fa = fa ? fa : N;
            bro[i] = son[fa];
            son[fa] = i;
        }
        dp(N);
        printf("%d\n", f[N][M]);
        return 0;
    }
}

namespace O3 {
    //没有上司的晚会
    const int MAX_N = 6000 + 5;
    int N, a[MAX_N];
    int son[MAX_N], bro[MAX_N], fath[MAX_N];
    int f[MAX_N][2], ans;
    void dp(int u) {
        f[u][1] = a[u];
        for (int v = son[u]; v; v = bro[v]) {
            dp(v);
            f[u][0] += max(f[v][0], f[v][1]);
            f[u][1] += f[v][0];
        }
    }
    int main() {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        while (true) {
            int u, v;
            scanf("%d%d", &u, &v);
            if (!u && !v) {
                break;
            }
            fath[u] = v;
            bro[u] = son[v];
            son[v] = u;
        }
        for (int i = 1; i <= N; i ++) {
            if (!fath[i]) {
                dp(i);
                int tmp = max(f[i][0], f[i][1]);
                ans += max(tmp, 0);
            }
        }
        printf("%d\n", ans);
        return 0;
    }
}

namespace O4{
    //警卫安排
    const int MAX_N = 720 + 5;
    const int INF32 = 999999999;
    int N, R;
    int son[MAX_N], bro[MAX_N];
    int a[MAX_N], f[MAX_N][3];
    void dp(int u) {
        f[u][1] = a[u];
        int tmp = INF32;
        for (int v = son[u]; v; v = bro[v]) {
            dp(v);
            int f12 = min(f[v][1], f[v][2]);
            f[u][0] += f12;
            f[u][1] += min(f[v][0], f12);
            f[u][2] += f12;
            tmp = min(tmp, f[v][1] - f12);
        }
        f[u][2] += tmp;
    }
    int main() {
        scanf("%d", &N);
        R = N * (N + 1) / 2;
        for (int i = 1; i <= N; i ++) {
            int k, m, s;
            scanf("%d", &k);
            scanf("%d%d", &a[k], &m);
            while (m --) {
                scanf("%d", &s);
                R -= s;
                bro[s] = son[k];
                son[k] = s;
            }
        }
        dp(R);
        printf("%d\n", min(f[R][1], f[R][2]));
        return 0;
    }
}

namespace O5 {
    //最长链
    // void dp(int u) {
    //     f[u][0] = -999999999;
    //     f[u][1] = -999999999;
    //     for (/*儿子v,边长w*/) {
    //         dp(v);
    //         f[u][1] = max(f[u][1], f[u][0] + f[v][0] + w);
    //         f[u][1] = max(f[v][1]);
    //         f[u][0] = max(f[u][0], f[v][0] + w);
    //     }
    // }
    int main() {
        //简化版问题
        static int a[100];
        int m = 20;
        int ans = -999999999;
        for (int i = 1, max_a = -999999999; i <= m; i ++) {
            ans = max(ans, a[i] + max_a);
            max_a = max(max_a, a[i]);
        }
        cout << ans << endl;

        return 0;
    }
}

// namespace O6 {
//     //铁路长度
//     void dp(int u) {
//         f[u][0] = 0;
//         int x = -999999999, y = -999999999;
//         for (/* 儿子v,边长w */) {
//             dp(v);
//             int f01 = max(f[v][0], f[v][1]);
//             int f12 = max(f[v][1], f[v][2]);
//             f[u][0] += f12;
//             int t = f01 + w - f12;
//             if (t > x) y = x, x = t;
//             else if (t > y) y = t;
//         }
//         f[u][1] = f[u][0] + x;
//         f[u][2] = f[u][0] + x + y;
//     }
// }

namespace P1 {
    //扩展欧几里得
    int exgcd(int a, int b, int &x, int &y) {
        if (b == 0) {
            x = 1;
            y = 0;
            return a;
        } else {
            int d = exgcd(b, a % b, y, x);
            y -= a / b * x;
            return d;
        }
    }

    int get_inverse(int a, int m) {
        int x, y, d;
        d = exgcd(a, m, x, y);
        if (d != 1) {
            return 0;               //没有逆元
        } else {
            return (x + m) % m;     //非负的逆元
        }
    }

    int main() {
        srand(time(0));
        int a, b, x, y;
        for (int i = 1; i <= 1000; i ++) {
            a = rand() % 100 + 1;
            b = rand() % 100 + 1;
            int d = exgcd(a, b, x, y);
            printf("a = %5d  ", a);
            printf("b = %5d  ", b);
            printf("x = %5d  ", x);
            printf("y = %5d  ", y);
            printf("ax + by = %5d\n", a * x + b * y);
            assert(x < b / d);
        }
        return 0;
    }
}

namespace P2 {
    //分解质因数
    void decom(int n) {
        for (int i = 2; i * i <= n; i ++) {
            if (n % i == 0) {
                printf("%d ", i);
                for (; n % i == 0; n /= i);
            }
        }
        if (n > 1) {
            printf("%d ", n);
        }
    }

    //计算欧拉函数
    int get_phi(int n) {
        int phi = n;
        for (int i = 2; i * i <= n; i ++) {
            if (n % i == 0) {
                phi = phi / i * (i - 1);
                for (; n % i == 0; n /= i);
            }
        }
        if (n > 1) {
            phi = phi / n * (n - 1);
        }
        return phi;
    }

    int main() {
        for (int i = 1; i <= 10; i ++) {
            int f = get_phi(i);
            printf("phi(%d)=%d\n", i, f);
        }
        return 0;
    }
}

namespace P3 {
    //线性求逆
    const int MAX_N = 1000000 + 5;
    int inv[MAX_N];
    void init_inverse(int n, int p) {
        inv[1] = 1;
        for (int i = 2; i <= n; i ++) {
            inv[i] = 1ll * (p - p / i) * inv[p % i] % p;
        }
    }

    int main() {
        init_inverse(10, 233);
        return 0;
    }
}

namespace P4 {
    //组合数递推打表
    int C[1005][1005];
    void init_comb(int N, int P) {
        for (int n = 0; n <= N; n ++) {
            C[n][0] = 1;
            for (int k = 1; k <= n; k ++) {
                C[n][k] = (C[n - 1][k - 1] + C[n - 1][k]) % P;
            }
        }
    }
}

namespace P5 {
    //组合数阶乘逆元打表
    int P, inv[1000005], fac[1000005], ifac[1000005];
    void init_comb(int N) {
        fac[0] = fac[1] = inv[1] = ifac[0] = ifac[1] = 1;
        for (int i = 2; i <= N; i ++) {
            inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
            fac[i] = 1ll * fac[i - 1] * i % P;
            ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
        }
    }
    int get_comb(int n, int k) {
        return 1ll * fac[n] * ifac[k] % P * ifac[n - k] % P;
    }
}

namespace P6 {
    //卢卡斯 + 组合数阶乘逆元打表
    int P, inv[1000005], fac[1000005], ifac[1000005];
    void init_comb() {
        int N = P - 1;
        fac[0] = fac[1] = inv[1] = ifac[0] = ifac[1] = 1;
        for (int i = 2; i <= N; i ++) {
            inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
            fac[i] = 1ll * fac[i - 1] * i % P;
            ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
        }
    }
    int get_comb(int n, int k) {
        return 1ll * fac[n] * ifac[k] % P * ifac[n - k] % P;
    }
    int get_comb_lucas(long long n, long long k) {
        if (n < k || n < 0 || k < 0) {
            return 0;
        } else if (n < P) {
            return get_comb(n, k);
        } else {
            return 1ll * get_comb_lucas(n / P, k / P) 
                * get_comb(n % P, k % P);
        }
    }
}

namespace Q1 {
    const int MAX_SEG = 100000;
    int total_node;
    struct SegmentNode {
        int max, son[2];
        int cnt;
    };
    SegmentNode node[MAX_SEG];
#ifdef Q1
    //动态构建的线段树
    void modify(int &i, ...) {
        i = i ? i : ++ total_node;
        //初始化node[i]
        //线段树基本操作
    }
#else
    //可持久化线段树
    void modify(int &i, ...) {
        node[++ total_node] = node[i];  //新建节点，复制节点信息
        i = total_node;                 //修改父亲节点记的儿子编号，父亲一定是刚刚新建的
        //线段树基本操作
    }
#endif


    const int MAX_VALUE = 100;

    //线段树查询第k大
    int segment_tree_query_kth(int i, int l, int r, int k) {
        if (l == r) {
            return l;
        }
        int mid = l + r >> 1;
        int r_cnt = node[node[i].son[1]].cnt;
        if (k <= r_cnt) {
            return segment_tree_query_kth(node[i].son[1], mid + 1, r, k);
        } else {
            return segment_tree_query_kth(node[i].son[0], l, mid, k - r_cnt);
        }
    }

    //线段树查询第k大·非递归
    int segment_tree_query_kth(int i, int k) {
        int l = 1, r = MAX_VALUE;
        while (l < r) {
            int mid = l + r >> 1;
            int r_cnt = node[node[i].son[1]].cnt;
            if (k <= r_cnt) {
                i = node[i].son[1];
                l = mid + 1;
            } else {
                i = node[i].son[0];
                r = mid;
                k -= r_cnt;
            }
        }
        return l;
    }

    //线段树相减的查询
    int segment_tree_query_kth(int iL, int iR, int k) {
        int l = 1, r = MAX_VALUE;
        while (l < r) {
            int mid = l + r >> 1;
            int r_cnt = node[node[iR].son[1]].cnt -
                        node[node[iL].son[1]].cnt;
            if (k <= r_cnt) {
                iL = node[iL].son[1];
                iR = node[iR].son[1];
                l = mid + 1;
            } else {
                iL = node[iL].son[0];
                iR = node[iR].son[0];
                r = mid;
                k -= r_cnt;
            }
        }
        return l;
    }
}

namespace Q2 {

    int exgcd(int a, int b, int &x, int &y) {
        if (b == 0) {
            x = 1;
            y = 0;
            return a;
        } else {
            int d = exgcd(b, a % b, y, x);
            y -= a / b * x;
            return d;
        }
    }
    //中国剩余定理
    int CRT(int k, int b[], int c[]) {
        int B = 1, a = 0;
        for (int i = 1; i <= k; i ++) B *= b[i];
        for (int i = 1; i <= k; i ++) {
            int Bi = B / b[i], x, y;
            exgcd(Bi, b[i], x, y);
            x = (x + b[i]) % b[i];
            int ai = Bi * x * c[i];
            a = (a + ai) % B;
        }
        return a;
    }

    int main() {
        int b[10] = {0, 3, 5, 7};
        int c[10] = {0, 2, 3, 2};
        int a = CRT(3, b, c);
        printf("%d\n", a);
        return 0;
    }
}

namespace R1 {
    //DFS序 苹果树
    const int MAX_N = 100000 + 5;
    int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    int N, M, dfi[MAX_N][2], dfi_;
    int a[MAX_N], c[MAX_N];

    void dfs(int u, int fa) {
        dfi[u][0] = ++ dfi_;
        for (int j = elast[u]; j; j = enext[j]) {
            if (ey[j] != fa) {
                dfs(ey[j], u);
            }
        }
        dfi[u][1] = dfi_;
    }

    void modify(int u) {
        int t = (a[u] ^ 1) - a[u];
        for (int j = dfi[u][0]; j <= N; j += j & -j) {
            c[j] ++;
        }
        a[u] ^= 1;
    }

    int query(int u) {
        int res = 0;
        for (int j = dfi[u][1]; j >= 1; j -= j & -j) {
            res += c[j];
        }
        for (int j = dfi[u][0] - 1; j >= 1; j -= j & -j) {
            res -= c[j];
        }
        return res;
    }

    int main() {
        scanf("%d", &N);
        for (int i = 1, j = 1; i < N; i ++) {
            int x, y;
            scanf("%d%d", &x, &y);
            ey[j] = y;
            enext[j] = elast[x];
            elast[x] = j ++;
            ey[j] = x;
            enext[j] = elast[y];
            elast[y] = j ++;
        }
        dfs(1, 0);
        return 0;
    }
}

namespace R2 {
    //KD树 K-D Tree

    const int MAX_N = 1000000 + 5;

    struct Point { 
        int x[2];       //平面的点，x[0]是x，x[1]是y
    } p[MAX_N];
    int D;              //D是用来给nth_element取中位数用的全局变量，=0或1，表示维度
    bool operator < (const Point &a, const Point &b) {
        return a.x[D] < b.x[D];
    }

    struct KDNode {
        Point p;        //切分点
        Point ld, ru;   //子树矩形范围的下限(左下顶点)、上限(右上顶点)
        int d;          //=0或者1，表示切分的维度
    } node[MAX_N];
    void update_range(int i, int j) {       //用儿子节点j的范围更新当前节点i的范围
        #define umin(a, b) ((a) = (a) > (b) ? (b) : (a))
        #define umax(a, b) ((a) = (a) < (b) ? (b) : (a))
        umin(node[i].ld.x[0], node[j].ld.x[0]);    //x轴下限
        umin(node[i].ld.x[1], node[j].ld.x[1]);    //y轴下限
        umax(node[i].ru.x[0], node[j].ru.x[0]);    //x轴上限
        umax(node[i].ru.x[1], node[j].ru.x[1]);    //y轴上限
    }

    int build_tree(int l, int r, int d) {
        //找中位数
        int i = l + r >> 1;
        D = d;
        nth_element(p + l, p + i, p + r + 1);
        //记录切分点、维度、范围
        node[i].p = node[i].ld = node[i].ru = p[i];
        node[i].d = d;
        //构建子树，更新范围
        if (l < i) update_range(i, build_tree(l, i - 1, !d));
        if (i < r) update_range(i, build_tree(i + 1, r, !d));
        return i;
    }


    int get_dis(Point a, Point b) {
        return (a.x[0] - b.x[0]) * (a.x[0] - b.x[0]) + (a.x[1] - b.x[1]) * (a.x[1] * b.x[1]);
    }
    //欧几里得、最近距离^2
    int get_dis_Euclid_min(Point ld, Point ru, Point q) {
        int dx = max(max(ld.x[0] - q.x[0], q.x[0] - ru.x[0]), 0);
        int dy = max(max(ld.x[1] - q.x[1], q.x[1] - ru.x[1]), 0);
        return dx * dx + dy * dy;
    }

    //查询欧几里得最近
    int ans;
    void query_nearest(int l, int r, Point q) {
        if (l > r) return;
        int i = l + r >> 1;
        if (get_dis_Euclid_min(node[i].ld, node[i].ru, q) >= ans) return;
        umin(ans, get_dis(node[i].p, q));
        int d = node[i].d;
        if (node[i].p.x[d] > q.x[d]) {
            query_nearest(l, i - 1, q);
            query_nearest(i + 1, r, q);
        } else {
            query_nearest(i + 1, r, q);
            query_nearest(l, i - 1, q);
        }
    }



    void main() {
        int N, root;
        //读入p[1~N]
        root = build_tree(1, N, 0);
        //...
    }
}

namespace S1 {
    /* CDQ分治 */
    namespace S1_1 {
        //二维偏序 - 归并排序
        struct Node {
            int a, b, f;
        } p[100005], p_[100005];
        void merge_sort(int L, int R) {
            if (L == R) {
                return;
            }
            int Mid = L + R >> 1;
            merge_sort(L, Mid);
            merge_sort(Mid + 1, R);
            for (int i = L, j = Mid + 1, k = L; k <= R; ) {
                if (i <= Mid && (j > R || p[i].b <= p[j].b)) {
                    p_[k ++] = p[i ++];
                } else {
                    p[j].f += i - L;    //[L,Mid]中已经选取了i-L个
                    p_[k ++] = p[j ++];
                }
            }
            for (int i = L; i <= R; i ++) {
                p[i] = p_[i];
            }
        }
    }

    namespace S1_2 {
        //二维偏序 - 树状数组
        int N, K, b[100005], f[100005], cnt[100005];
        int query(int x) {
            int res = 0;
            for (int j = x; j >= 1; j -= j & -j) {
                res += cnt[j];
            }
            return res;
        }
        void modify(int x) {
            for (int j = x; j <= K; j += j & -j) {
                cnt[j] ++;
            }
        }
        void solve() {
            for (int i = 1; i <= N; i ++) {
                f[i] = query(b[i]);
                modify(b[i]);
            }
        }
    } 

    namespace S1_3 {
        //三维偏序
        int N, K, cnt[200005];
        struct Point {
            int a, b, c, f;
        } p[100005], p_[100005];

        int query(int x) {
            int res = 0;
            for (int j = x; j >= 1; j -= j & -j) {
                res += cnt[j];
            }
            return res;
        }
        void modify(int x, int val) {
            for (int j = x; j <= K; j += j & -j) {
                cnt[j] += val;
            }
        }

        void solve(int L, int R) {
            if (L == R) {
                return;
            }
            int Mid = L + R >> 1;
            solve(L, Mid);
            solve(Mid + 1, R);
            for (int i = L, j = Mid + 1, k = L; k <= R; ) {
                if (i <= Mid && (j > R || p[i].b <= p[j].b)) {
                    modify(p[i].c, 1);  //从[L,Mid]中选取时，修改树状数组
                    p_[k ++] = p[i ++];
                } else {
                    p[j].f += query(p[j].c);    //从[Mid+1,R]中选取时，查询树状数组
                    p_[k ++] = p[j ++];
                }
            }
            for (int i = L; i <= Mid; i ++) {   //清空树状数组，不能用memset等方式
                modify(p[i].c, -1);
            }
            for (int i = L; i <= R; i ++) {
                p[i] = p_[i];
            }
        }
    }
}

namespace S2 {
    //点分治 - 树的统计
    namespace S2A {
        /*
        const int MAX_N = 1000000 + 5;

        int a[MAX_N], n, ans;
        void dfs(int x, int d) {   //遍历子树，将距离加入a数组
            a[++ n] = d;
            for (x 的儿子 y) {
                dfs(y, d + 边权);
            }
        }
        void counting(int u, int k) { //统计LCA(x,y)在u子树内，距离<=k的数量
            dfs(u, 0);
            sort(a + 1, a + 1 + n);
            for (int i = 1, j = n; i < j; i ++) {
                for (; j > i && a[i] + a[j] > K; j --);
                ans += j - i;   //a[i]可以和a[i+1]..a[j]配对，共j-i个
            }
        }

        int size[MAX_N], c;
        void dfs_find_centroid(int u, int fa) {
            int max_size = 0;
            size[u] = 1;
            for (u 的相邻点 v) {
                if (v != fa) {
                    dfs_find_centroid(v, u);
                    size[u] += size[v];
                    max_size = max(max_size, size[v]);
                }
            }
            max_size = max(max_size, n - size[u]);
            c = max_size * 2 <= n ? u : c;
        }
        */
    }
}

namespace T1 {
    //复习数学

    //快速幂
    int power_mod(int a, int n, int p) {
        int res = 1;
        a %= p;
        for (; n; n >>= 1) {
            if (n & 1) res = 1ll * res * a % p;
            a = 1ll * a * a % p;
        }
        return res;
    }
    //暴力判质数
    bool is_prime(long long n) {
        if (n < 2 || n > 2 && ~n & 1) {
            return false;
        }
        for (int i = 3; 1ll * i * i <= n; i += 2) {
            if (n % i == 0) {
                return false;
            }
        }
        return true;
    }
    namespace T1_euler {
        const int MAX_N = 1e7 + 5;
        //欧拉筛(线性筛)
        bool is_prime[MAX_N];
        int pc, p[MAX_N];
        void init_prime(int n) {
            for (int i = 2; i <= n; i ++) is_prime[i] = 1;
            for (int i = 2; i <= n; i ++) {
                if (is_prime[i]) p[++ pc] = i;
                for (int j = 1; j <= pc && i * p[j] <= n; j ++) {
                    is_prime[i * p[j]] = 0;
                    if (i % p[j] == 0) break;
                }
            }
        }
    }
    //暴力分解质因数
    void decom(int n) {
        for (int i = 2; i * i <= n; i ++) {
            if (n % i == 0) {
                printf("%d ", i);
                for (; n % i == 0; n /= i);
            }
        }
        if (n > 1) {
            printf("%d ", n);
        }
    }
    namespace T2_decom {
        const int MAX_N = 1e7 + 5;
        //线性筛优化分解质因数
        bool is_prime[MAX_N];
        int pc, p[MAX_N], minp[MAX_N];
        void init_prime(int n) {
            for (int i = 2; i <= n; i ++) is_prime[i] = 1;
            for (int i = 2; i <= n; i ++) {
                if (is_prime[i]) {
                    p[++ pc] = i;
                    minp[i] = i;
                }
                for (int j = 1; j <= pc && i * p[j] <= n; j ++) {
                    is_prime[i * p[j]] = 0;
                    minp[i * p[j]] = p[j];
                    if (i % p[j] == 0) break;
                }
            }
        }
        void decom(int n) {
            for (; n > 1; n /= minp[n]) {
                printf("%d ", minp[n]);
            }
        }
    }
    int exgcd(int a, int b, int &x, int &y) {
        if (b == 0) {
            x = 1, y = 0;
            return a;
        } else {
            int d = exgcd(b, a % b, y, x);
            y -= a / b * x;
            return d;
        }
    }
}

int main() {
}
