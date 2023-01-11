#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;

int N;
i64 L, ans;
char s[MAX_N];
int total, son[MAX_N][2], dep[MAX_N];

int main() {
    scanf("%d%lld", &N, &L);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", s + 1);
        int len = strlen(s + 1), k = 0;
        for (int j = 1; j <= len; j ++) {
            int c = s[j] - '0';
            if (!son[k][c]) {
                son[k][c] = ++ total;
                dep[total] = dep[k] + 1;
            }
            k = son[k][c];
        }
    }
    for (int i = 0; i <= total; i ++) {
        if ((son[i][0] > 0) + (son[i][1] > 0) == 1) {
            i64 t = L - dep[i];
            ans ^= t ^ -t;
        }
    }
    printf(ans ? "Alice\n" : "Bob");
    return 0;
}