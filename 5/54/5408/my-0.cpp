#include <cstdio>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 50000 + 5;
const int INF_INT = 999999999;
const int P = 100000007;

int n;
int m;
int a[MAX_N];
int b[MAX_N];
int c[MAX_N];
int f[MAX_M];
int g[MAX_M];
int que_head;
int que_tail;
int que_maxf;
int que_sumg;
int que[MAX_M];
int tf[MAX_M];
int tg[MAX_M];

void queue_push_tail(int k) {
    while (que_head != que_tail) {
        int kk = que[que_tail - 1];
        if (tf[kk] < tf[k]) {
            if (tf[kk] == que_maxf) {
                que_sumg -= tg[kk];
                que_sumg += que_sumg < 0 ? P : 0;
            }
            que_tail --;
        } else {
            break;
        }
    }
    if (que_head == que_tail) {
        que_maxf = tf[k];
        que_sumg = tg[k];
    } else if (que_maxf == tf[k]) {
        que_sumg += tg[k];
        que_sumg -= que_sumg >= P ? P : 0;
    }
    que[que_tail] = k;
    que_tail ++;
}

void queue_pop_head(int k) {
    while (que_head != que_tail) {
        int kk = que[que_head];
        if (kk < k) {
            que_sumg -= tg[kk];
            que_sumg += que_sumg < 0 ? P : 0;
            que_head ++;
        } else {
            break;
        }
    }
    if (que_head != que_tail) {
        int kk = que[que_head];
        if (que_maxf != tf[kk]) {
            que_maxf = tf[kk];
            que_sumg = 0;
            for (int q = que_head; q != que_tail; q ++) {
                k = que[q];
                if (que_maxf == tf[k]) {
                    que_sumg += tg[k];
                    que_sumg -= que_sumg >= P ? P : 0;
                } else {
                    break;
                }
            }
        }
    } else {
        que_maxf = -INF_INT;
        que_sumg = 0;
    }
}

int main() {
    scanf("%d%d", &n, &m);
    for (int j = 1; j <= m; j ++) {
        f[j] = -INF_INT;
        g[j] = 0;
    }
    f[0] = 0;
    g[0] = 1;
    for (int i = 1; i <= n; i ++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        for (int j0 = 0; j0 < a; j0 ++) {
            for (int k = 0, j; (j = j0 + k * a) <= m; k ++) {
                tf[k] = f[j] - k * c;
                tg[k] = g[j];
            }
            que_head = 0;
            que_tail = 0;
            que_maxf = -INF_INT;
            que_sumg = 0;
            for (int k = 0, j; (j = j0 + k * a) <= m; k ++) {
                queue_push_tail(k);
                queue_pop_head(k - b);
                f[j] = que_maxf + k * c;
                g[j] = que_sumg;
            }
        }
    }
    int ansf = -INF_INT;
    int ansg = 0;
    for (int j = m; j >= 0; j --) {
        if (ansf < f[j]) {
            ansf = f[j];
            ansg = g[j];
        } else if (ansf == f[j]) {
            ansg += g[j];
            ansg -= ansg >= P ? P : 0;
        }
    }
    printf("%d\n", ansf);
    printf("%d\n", ansg);
    return 0;
}