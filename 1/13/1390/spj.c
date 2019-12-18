#include <stdio.h>

#define MAX_N 20
#define MAX_BUFFER (1 << 20)
#define INF32 999999999

int N, nb, nc, nd, ans_n;
char b[MAX_N], c[MAX_N], d[MAX_N];
char rb[MAX_BUFFER];

void dfs(char a, int nb, int sb, int nc, int sc, int nd, int now_n) {
    if (nd >= N) {
        ans_n = ans_n > now_n ? now_n : ans_n;
        return;
    }
    if (now_n >= ans_n) {
        return;
    }
    if (a >= 'a' && a == d[nd]) {
        dfs(a - 1, nb, sb, nc, sc, nd + 1, now_n + 1);
    } else if (nb > 0 && b[nb - 1] == d[nd]) {
        char x = b[nb - 1];
        b[nb - 1] = 0;
        dfs(a, nb - 1, sb ^ 1 << x - 'a', nc, sc, nd + 1, now_n + 1);
        b[nb - 1] = x;
    } else if (nc > 0 && c[nc - 1] == d[nd]) {
        char x = c[nc - 1];
        c[nc - 1] = 0;
        dfs(a, nb, sb, nc - 1, sc ^ 1 << x - 'a', nd + 1, now_n + 1);
        c[nc - 1] = x;
    } else if (nc > 0 && (sc >> d[nd] & 1)) {
        return;
    } else if (nb > 0 && (sb >> d[nd] & 1)) {
        char x = b[nb - 1];
        b[nb - 1] = 0;
        c[nc] = x;
        dfs(a, nb - 1, sb ^ 1 << x - 'a', nc + 1, sc ^ 1 << x - 'a', nd, now_n + 1);
        b[nb - 1] = x;
        c[nc] = 0;
    } else {
        if (a >= 'a') {
            c[nc] = a;
            dfs(a - 1, nb, sb, nc + 1, sc ^ 1 << a - 'a', nd, now_n + 1);
            c[nc] = 0;

            b[nb] = a;
            dfs(a - 1, nb + 1, sb ^ 1 << a - 'a', nc, sc, nd, now_n + 1);
            b[nb] = 0;
        }
        if (nb > 0) {
            char x = b[nb - 1];
            b[nb - 1] = 0;
            c[nc] = x;
            dfs(a, nb - 1, sb ^ 1 << b[nb - 1] - 'a', nc + 1, sc ^ 1 << b[nb - 1] - 'a', nd, now_n + 1);
            c[nc] = 0;
            b[nb - 1] = x;
        }
    }
}

double judge() {
    //读取输入
    FILE* fin = fopen("INPUT.TXT", "r");
    fscanf(fin, "%d", &N);
    fscanf(fin, "%s", d);
    for (int i = 0, j = N - 1; i < j; i ++, j --) {
        char tmp = d[i];
        d[i] = d[j];
        d[j] = tmp;
    }
    fclose(fin);

    //计算正确最小步数
    ans_n = INF32;
    dfs('a' + N - 1, 0, 0, 0, 0, 0, 0);
    if (ans_n == INF32) {   //该输出NO，说明SPJ写错了
        return -1;
    }

    //读取选手输出
    FILE* fout = fopen("OUTPUT.TXT", "r");
    char a = 'a' + N - 1;
    int user_n = 0;
    nd = 0;
    while (fscanf(fout, "%[^\n]\n", rb) == 1) {
        if (++ user_n > ans_n) {
            break;
        }
        int len;
        for (len = 0; len < MAX_BUFFER && rb[len]; len ++);
        if (len == MAX_BUFFER) {    //输出格式错误
            return 0;
        }
        for (; len > 0 && (rb[len - 1] == ' ' || rb[len - 1] == '\r' || rb[len - 1] == '\n' || rb[len - 1] == '\t'); len --);
        if (len != 5) { //输出格式错误
            return 0;
        }
        if (rb[0] < 'a' || rb[0] >= 'a' + N ||
            rb[1] != ' ' || rb[3] != ' ' ||
            rb[2] < 'A' || rb[2] > 'C' ||
            rb[4] < 'B' || rb[4] > 'D' || rb[2] >= rb[4]
            ) {         //输出格式错误
            return 0;
        }
        //检验操作的合法性
        if (rb[2] == 'A' && a != rb[0] ||
            rb[2] == 'B' && (nb == 0 || b[nb - 1] != rb[0]) ||
            rb[2] == 'C' && (nc == 0 || c[nc - 1] != rb[0]) ||
            rb[4] == 'D' && d[nd] != rb[0]
            ) {
            return 0;
        }
        //进行操作
        if (rb[2] == 'A') {
            if (rb[4] == 'B') {
                b[nb ++] = a --;
            } else if (rb[4] == 'C') {
                c[nc ++] = a --;
            } else if (rb[4] == 'D') {
                nd ++, a --;
            } else {
                return 0;
            }
        } else if (rb[2] == 'B') {
            if (rb[4] == 'C') {
                c[nc ++] = b[-- nb];
            } else if (rb[4] == 'D') {
                nd ++, nb --;
            } else {
                return 0;
            }
        } else if (rb[2] == 'C') {
            if (rb[4] == 'D') {
                nd ++, nc --;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
    if (user_n != ans_n) {  //操作步数不对
        return 0;
    }
    if (nd != N) {      //方案不对
        return 0;
    }
    return 1;
}

int main() {
    double score = judge();
    printf("%.3f\n", score);
    return 0;
}