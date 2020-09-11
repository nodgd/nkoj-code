#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20000 + 5;

int N, Q, T;
int fath[MAX_N], dis[MAX_N], a[233];
char buf[233];

int get_fath(int u) {
    if (fath[u] != u) {
        int fa = fath[u];
        fath[u] = get_fath(fath[u]);
        dis[u] ^= dis[fa];
    }
    return fath[u];
}

int main() {
    while (scanf("%d%d", &N, &Q) == 2 && N && Q) {
        printf("Case %d:\n", ++ T);
        for (int i = 0; i <= N; i ++) {
            fath[i] = i, dis[i] = 0;
        }
        int cnt_I = 0, ex = 0;
        while (Q --) {
            scanf("%s", buf);
            if (buf[0] == 'Q') {
                int k, res = 0;
                scanf("%d", &k);
                set<int> rt;
                for (int i = 1, p, q; i <= k; i ++) {
                    scanf("%d", &p);
                    q = get_fath(p);
                    res ^= dis[p];
                    if (q != N) {
                        if (rt.count(q)) {
                            rt.erase(q);
                        } else {
                            rt.insert(q);
                        }
                    }
                }
                if (rt.size()) {
                    if (!ex) printf("I don't know.\n");
                } else {
                    if (!ex) printf("%d\n", res);
                }
            } else {
                cnt_I ++;
                gets(buf);
                int p, q, v;
                if (sscanf(buf, "%d %d %d", &p, &q, &v) == 3) {
                    int fp = get_fath(p);
                    int fq = get_fath(q);
                    if (fp > fq) swap(fp, fq), swap(p, q);
                    if (fp != fq) {
                        fath[fp] = fq, dis[fp] = dis[p] ^ dis[q] ^ v;
                    } else if (v ^ dis[p] ^ dis[q]) {
                        if (!ex) printf("The first %d facts are conflicting.\n", cnt_I);
                        ex = 1;
                    }
                } else {
                    v = q;
                    int fp = get_fath(p);
                    if (fp != N) {
                        fath[fp] = N, dis[fp] = dis[p] ^ v;
                    } else if (v ^ dis[p]) {
                        if (!ex) printf("The first %d facts are conflicting.\n", cnt_I);
                        ex = 1;
                    }
                }
            }
        }
    }
    return 0;
}