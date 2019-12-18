#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 26 + 5;

int N, ans_n;
char b[MAX_N], c[MAX_N], d[MAX_N];
char now_op[MAX_N << 4], ans_op[MAX_N << 4];

void dfs(char a, int nb, int sb, int nc, int sc, int nd, char* op, int now_n) {
    // b[nb] = 0, c[nc] = 0;
    // printf("a=%c, nb=%d<%s>, nc=%d<%s>, nd=%d   \n", a, nb, b, nc, c, nd);
    if (nd >= N) {
        // printf("ret\n");
        if (ans_n > now_n) {
            ans_n = now_n;
            for (int i = 0; i < now_n * 3; i ++) {
                ans_op[i] = now_op[i];
            }
        }
        return;
    }
    if (now_n >= ans_n) {
        return;
    }
    if (a >= 'a' && a == d[nd]) {
        // printf("case_AD\n");
        op[0] = a;
        op[1] = 'A';
        op[2] = 'D';
        dfs(a - 1, nb, sb, nc, sc, nd + 1, op + 3, now_n + 1);
    } else if (nb > 0 && b[nb - 1] == d[nd]) {
        // printf("case_BD\n");
        char x = b[nb - 1];
        b[nb - 1] = 0;
        op[0] = x;
        op[1] = 'B';
        op[2] = 'D';
        dfs(a, nb - 1, sb ^ 1 << x - 'a', nc, sc, nd + 1, op + 3, now_n + 1);
        b[nb - 1] = x;
    } else if (nc > 0 && c[nc - 1] == d[nd]) {
        // printf("case_CD\n");
        char x = c[nc - 1];
        c[nc - 1] = 0;
        op[0] = x;
        op[1] = 'C';
        op[2] = 'D';
        dfs(a, nb, sb, nc - 1, sc ^ 1 << x - 'a', nd + 1, op + 3, now_n + 1);
        c[nc - 1] = x;
    } else if (nc > 0 && (sc >> d[nd] & 1)) {
        // printf("case_ret\n");
        return;
    } else if (nb > 0 && (sb >> d[nd] & 1)) {
        // printf("case_BC\n");
        char x = b[nb - 1];
        b[nb - 1] = 0;
        c[nc] = x;
        op[0] = x;
        op[1] = 'B';
        op[2] = 'C';
        dfs(a, nb - 1, sb ^ 1 << x - 'a', nc + 1, sc ^ 1 << x - 'a', nd, op + 3, now_n + 1);
        b[nb - 1] = x;
        c[nc] = 0;
    } else {
        // printf("case_AC_AB_BC\n");
        if (a >= 'a') {
            c[nc] = a;
            op[0] = a;
            op[1] = 'A';
            op[2] = 'C';
            dfs(a - 1, nb, sb, nc + 1, sc ^ 1 << a - 'a', nd, op + 3, now_n + 1);
            c[nc] = 0;

            b[nb] = a;
            op[0] = a;
            op[1] = 'A';
            op[2] = 'B';
            dfs(a - 1, nb + 1, sb ^ 1 << a - 'a', nc, sc, nd, op + 3, now_n + 1);
            b[nb] = 0;
        }
        if (nb > 0) {
            char x = b[nb - 1];
            b[nb - 1] = 0;
            c[nc] = x;
            op[0] = x;
            op[1] = 'B';
            op[2] = 'C';
            dfs(a, nb - 1, sb ^ 1 << b[nb - 1] - 'a', nc + 1, sc ^ 1 << b[nb - 1] - 'a', nd, op + 3, now_n + 1);
            c[nc] = 0;
            b[nb - 1] = x;
        }
    }
}

int main() {
    scanf("%d", &N);
    scanf("%s", d);
    reverse(d, d + N);
    ans_n = 999999999;
    dfs('a' + N - 1, 0, 0, 0, 0, 0, now_op, 0);
    if (ans_n < N * 3) {
        for (int i = 0; i < ans_n; i ++) {
            printf("%c %c %c\n", ans_op[i * 3], ans_op[i * 3 + 1], ans_op[i * 3 + 2]);
        }
    } else {
        printf("NO\n");
    }
    return 0;
}