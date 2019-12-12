#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;

char str[MAX_N];
int p, q;
int na, nb, a[MAX_N], b[MAX_N];

int main() {
    scanf("%d%d", &p, &q);
    scanf("%s", str);
    na = strlen(str);
    for (int i = 0; i < na; i ++) {
        char ch = str[na - 1 - i];
        a[i] = ch <= '9' ? ch - '0' : ch - 'a' + 10;
    }
    for (nb = 0; na > 0; nb ++) {
        int t = 0;
        for (int i = na - 1; i >= 0; i --) {
            int nt = (t * p + a[i]) % q;
            a[i] = (t * p + a[i]) / q;
            t = nt;
        }
        b[nb] = t;
        for (; na > 0 && a[na - 1] == 0; na --);
    }
    for (int i = 0; i < nb; i ++) {
        str[nb - 1 - i] = b[i] <= 9 ? b[i] + '0' : b[i] - 10 + 'a';
    }
    str[nb] = 0;
    printf("%s\n", str);
    return 0;
}