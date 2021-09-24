#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <queue>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

char buf[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 1500 + 5;

int N, M, K;
int a[MAX_N][MAX_N];
long long Ans, S;
int vis[MAX_N];
int c[MAX_N][MAX_N], cn[MAX_N];

void solve() {
    


}

int main() {
    freopen("input.txt", "r", stdin);
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = read_int();
        }
    }
    fclose(stdin);

    solve();

    freopen("output.txt", "r", stdin);
    S = read_int();
    if (S != ans) judge_exit(0);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int t = read_int();
            if (t < -1 || t >= K) judge_exit(0);
            if (t >= 0) {
                if (vis[t] == i) judge_exit(0)
                vis[t] = i;
                c[t][++ cn[t]] = a[i][j];
            }
        }
    }
    fclose(stdin);
    
    long long S_ = 0;
    for (int i = 1; i <= K; i ++) {
        if (cn[i] != N) judge_exit(0);
        sort(c[i] + 1, c[i] + N + 1);
        for (int l = 1, r = N; l < r; l ++, r --) {
            S_ += c[i][r] - c[i][l];
        }
    }
    if (S != S_) judge_exit(0);
    judge_exit(1);
    return 0;
}