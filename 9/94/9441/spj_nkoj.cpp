#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;
const int MAX_B = 200000 + 5;
const int MAX_L = 10 + 5;

int T, N, B;
vector<int*> permu[MAX_L];
int gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}
int exgcd(int a, int b, int &x, int &y) {
    if (!b) return x = 1, y = 0, a;
    int d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
int inv(int a, int b) {
    int x, y, d;
    d = exgcd(a, b, x, y);
    if (d != 1) return 0;
    if (x < 0) x += b / d;
    return x;
}
bool next_permu(int a[], int n) {
    register int i, j, t;
    for (i = n - 2; i >= 0 && a[i] > a[i + 1]; i --);
    if (i < 0) return false;
    for (j = n - 1; a[i] > a[j]; j --);
    t = a[i], a[i] = a[j], a[j] = t;
    for (i ++, j = n - 1; i < j; i ++, j --) t = a[i], a[i] = a[j], a[j] = t;
    return true;
}
void init_permu(int l) {
    static int p[MAX_L];
    for (int i = 0; i < l; i ++) {
        p[i] = i;
    }
    do {
        int good_p = 1;
        for (int i = 0; i < l; i ++) {
            good_p &= p[i] != i;
        }
        if (good_p) {
            int *q = new int[l];
            for (int i = 0; i < l; i ++) {
                q[i] = p[i];
            }
            permu[l].push_back(q);
        }
    } while (next_permu(p, l));
}
struct Answer {
    int len, pos, val[MAX_L];
    void calcul() {
        if (len) return;
        static int p[MAX_L], vis[MAX_L];
        for (int l = 2; ; l ++) {
            if (permu[l].empty()) {
                init_permu(l);
            }
            for (const int* p: permu[l]) {
                for (int c = 2; c < 1 << l; c += 2) {
                    int good_p_c = 1;
                    for (int i = 0; i < l; i ++) {
                        vis[i] = 0;
                    }
                    for (int i = 0; i < l && good_p_c; i ++) {
                        if (vis[i]) continue;
                        int j = i, u = 1, v = 0, w;
                        do {
                            u <<= 1;
                            u -= u >= B ? B : 0;
                            v = v << 1 | (c >> j & 1);
                            v -= v >= B ? B : 0;
                            vis[j] = 1;
                            j = p[j];
                        } while (j != i);
                        u = 1 - u;
                        u += u < 0 ? B : 0;
                        w = gcd(u, B);
                        if (v % w) {
                            good_p_c = 0;
                            break;
                        }
                        int uu = u / w, vv = v / w, bb = B / w;
                        int t_ = 1ll * vv * inv(uu, bb) % bb, t, good_t = 0;
                        for (; t_ < B; t_ += bb) {
                            j = i, t = t_, good_t = 1;
                            do {
                                val[j] = t;
                                t = t << 1 | (c >> j & 1);
                                good_t &= (t >= B) == (c >> j + 1 & 1);
                                t -= t >= B ? B : 0;
                                j = p[j];
                            } while (j != i && good_t);
                            if (good_t) break;
                        }
                        good_p_c &= good_t;
                    }
                    if (good_p_c) {
                        len = l;
                        for (pos = 0; ~c >> pos & 1; pos ++);
                        return;
                    }
                }
            }
        }
    }
} ans[MAX_B];

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d%d", &N, &B);
        ans[B].calcul();
        static int a[MAX_N], b[MAX_N];
        if (ans[B].len > N) {
            if (fscanf(fout, "%d", &a[0]) != 1 || a[0] != -1) {
                sprintf(buf, "Case %d: wrong answer, expect -1.", tid);
                judge_exit(0, buf);
            }
        } else {
            for (int i = N - 1; i >= 0; i --) {
                if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 0 || a[i] >= B) {
                    sprintf(buf, "Case %d: wrong answer, out of range [%d,%d).", tid, 0, B);
                    judge_exit(0, buf);
                }
            }
            int ov = 0;
            for (int i = 0; i < N; i ++) {
                ov += a[i] << 1;
                b[i] = ov < B ? ov : ov - B;
                ov = ov < B ? 0 : 1;
                if (a[i] == 0 && b[i] == 0) {
                    sprintf(buf, "Case %d: wrong answer, digit 0 appear at same position.", tid);
                    judge_exit(0, buf);
                }
            }
            if (ov != 0) {
                sprintf(buf, "Case %d: wrong answer, overflow after multiple 2.", tid);
                judge_exit(0, buf);
            }
            sort(a, a + N);
            sort(b, b + N);
            for (int i = 0; i < N; i ++) {
                if (a[i] != b[i]) {
                    sprintf(buf, "Case %d: wrong answer, unequal multiset of digits.", tid);
                    judge_exit(0, buf);
                }
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    sprintf(buf, "OK: %d answers.", T);
    judge_exit(1, buf);
    return 0;
}