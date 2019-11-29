#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
const int MAX_N = 500000 + 5;

char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
int N, fath[MAX_N], top[MAX_N], tip[MAX_N];
char br[MAX_N];
i64 ans[MAX_N], answer;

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

int main() {
    scanf("%d", &N);
    scanf("%s", br + 1);
    for (int i = 2; i <= N; i ++) {
        fath[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        if (br[i] == ')') {
            int j = top[fath[i]];
            if (br[j] == '(') {
                j = fath[j];
                ans[i] = ans[j] + 1;
                tip[i] = j;
                top[i] = top[j] ? top[j] : j;
            }
        } else {
            tip[i] = i;
            top[i] = i;
        }
    }
    for (int i = 1; i <= N; i ++) {
        ans[i] += ans[fath[i]];
        answer ^= i * ans[i];
    }
    printf("%lld\n", answer);
    return 0;
}