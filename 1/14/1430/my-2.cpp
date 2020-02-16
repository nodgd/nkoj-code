#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 200 + 5;
const int MAX_M = 20000 + 5;

int N, a[MAX_N], vAl[MAX_N];
int M, val[MAX_M], cnt[MAX_M];
int m, v[MAX_M], c[MAX_M];      //因为要多次使用，所以每次从val,cnt复制到v,c里面使用

bool try_solve(int a12, int a13, int a23) {
    a[1] = a12 + a13 - a23 >> 1;
    a[2] = a12 - a[1];
    a[3] = a13 - a[1];
    if (a[1] < 0 || a[2] < 0 || a[3] < 0 || a[2] + a[3] != a23) {
        return false;
    }
    //复制一份val,cnt数组
    m = M;
    for (int i = 1; i <= M; i ++) {
        v[i] = val[i];
        c[i] = cnt[i];
    }
    //先把a12,a13,a23都删了
    #define erase(x) {                                  \
        int k = lower_bound(v + 1, v + 1 + m, x) - v;   \
        if (v[k] != x || c[k] -- <= 0) return false;    \
    }
    erase(a12);
    erase(a13);
    erase(a23);
    for (int i = 4, k = 1; i <= N; i ++) {
        for (; !c[k]; k ++);
        a[i] = v[k] - a[1];
        if (a[i - 1] > a[i]) {
            return false;
        }
        for (int j = 1; j < i; j ++) {
            erase(a[j] + a[i]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return true;
}

int main() {
    N = read_int();
    m = N * (N - 1) >> 1;
    for (int i = 1; i <= m; i ++) {
        val[i] = read_int();
    }
    sort(val + 1, val + 1 + m);
    for (int i = 1; i <= N; i ++) {
        vAl[i] = val[i];
    }
    val[0] = 123456789;
    for (int i = 1; i <= m; i ++) {
        if (val[M] != val[i]) {
            val[++ M] = val[i];
        }
        cnt[M] ++;
    }
    for (int i = 3; i <= N; i ++) {
        if (try_solve(vAl[1], vAl[2], vAl[i])) {    //返回true表示搞定了
            return 0;
        }
    }
    printf("Impossible\n");
    return 0;
}