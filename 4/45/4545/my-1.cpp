#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int Ty, N, Q, Ans, ql, qr;
char s[MAX_N];

namespace PAM {
    int rt, rt0, total, last;
    struct Node {
        int go[26], len, fail;
    } node[MAX_N];

    void init() {
        for (int i = 1; i <= total; i ++) node[i] = node[0];
        node[last = rt = 1].len = -1;
        node[total = rt0 = 2].len = 0;
        node[rt0].fail = rt;
    }
    void extend(int c, int pos) {
        int p = last, q, l;
        for (; ((l = pos - node[p].len - 1) < ql || s[pos] != s[l]) && p != rt; p = node[p].fail);
        if (node[p].go[c]) return last = node[p].go[c], (void)0;
        last = q = ++ total;
        node[p].go[c] = q;
        node[q].len = node[p].len + 2;
        if (p == rt) return node[q].fail = rt0, (void)0;
        p = node[p].fail;
        for (; ((l = pos - node[p].len - 1) < ql || s[pos] != s[l]) && p != rt; p = node[p].fail);
        node[q].fail = l >= ql && s[pos] == s[l] ? node[p].go[c] : rt0;
    }
}

int main() {
    scanf("%d%d%d", &Ty, &N, &Q);
    scanf("%s", s + 1);
    for (; Q --; ) {
        scanf("%d%d", &ql, &qr);
        ql = ql ^ Ty * Ans;
        qr = qr ^ Ty * Ans;
        // printf("ql=%d, qr=%d\n", ql, qr);
        PAM::init();
        for (int i = ql; i <= qr; i ++) {
            PAM::extend(s[i] - 'a', i);
        }
        printf("%d\n", Ans = PAM::total - 2);
    }
    return 0;
}