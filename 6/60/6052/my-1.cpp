#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}

const int MAX_N = 1000 + 5;

int N, M, ans;
char a[MAX_N];
int fu[MAX_N], fl[MAX_N], fr[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1, k; j <= M; j ++) {
            do a[j] = read_char(); 
            while (a[j] < 'A');
            fu[j] = a[j] == 'F' ? fu[j] + 1 : 0;
            for (k = j - 1; k >= 1 && fu[k] >= fu[j]; k = fl[k]);
            fl[j] = k;
        }
        for (int j = M, k; j >= 1; j --) {
            for (k = j + 1; k <= M && fu[k] >= fu[j]; k = fr[k]);
            fr[j] = k;
            ans = max(ans, fu[j] * (fr[j] - fl[j] - 1));
        }
    }
    printf("%d\n", ans * 3);
    return 0;
}