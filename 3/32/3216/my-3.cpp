#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 50000 + 25;

char str[MAX_N];
int p, q, kp, kq, mp, mq;
int na, nb, a[MAX_N], b[MAX_N];

int main() {
    scanf("%d%d", &p, &q);
    kp = 30.9 / log2(p);
    kq = 30.9 / log2(q);
    mp = pow(p, kp);
    mq = pow(q, kq);
    scanf("%s", str);
    int len_a = strlen(str);
    na = (len_a - 1) / kp + 1;
    for (int i = 0; i < na; i ++) {
        for (int j = kp - 1; j >= 0; j --) {
            char ch = str[len_a - 1 - (i * kp + j)];
            ch = ch < '0' ? '0' : ch;
            int aij = ch <= '9' ? ch - '0' : ch - 'a' + 10;
            a[i] = a[i] * p + aij;
        }
    }
    for (nb = 0; na > 0; nb ++) {
        i64 t = 0;
        for (int i = na - 1; i >= 0; i --) {
            t = t * mp + a[i];
            int ai = t / mq;
            t -= 1ll * ai * mq;
            a[i] = ai;
        }
        b[nb] = t;
        for (; na > 0 && a[na - 1] == 0; na --);
    }
    int len_b = nb * kq;
    for (int i = 0; i < nb; i ++) {
        for (int j = 0; j < kq; j ++) {
            int nbi = b[i] / q;
            int bij = b[i] - nbi * q;
            b[i] = nbi;
            str[len_b - 1 - (i * kq + j)] = bij <= 9 ? bij + '0' : bij - 10 + 'a';
        }
    }
    str[len_b] = 0;
    for (int i = 0; i < len_b; i ++) {
        if (str[i] != '0') {
            printf("%s\n", str + i);
            break;
        }
    }
    return 0;
}