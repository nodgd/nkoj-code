#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int MAX_M = 20 + 5;
const int MAX_2M = 1 << 20 | 5;

int N, Ka, Kb;
char s[MAX_N];
int M, vis[32];
int l[MAX_2M], r[MAX_2M], c[MAX_2M], f[MAX_2M];

int main() {
    scanf("%d%d%d%s", &N, &Ka, &Kb, s + 1);
    for (int i = 1; i <= N; i ++) {
        if (!vis[s[i] - 'a']) {
            l[1 << M] = 9999;
            vis[s[i] - 'a'] = ++ M;
        }
        int j = vis[s[i] - 'a'] - 1;
        l[1 << j] = min(l[1 << j], i);
        r[1 << j] = max(r[1 << j], i);
        c[1 << j] ++;
    }
    l[0] = 9999, f[0] = 1;
    for (int s = 1, i; s < 1 << M; s ++) {
        for (i = 0; ~s >> i & 1; i ++);
        l[s] = min(l[1 << i], l[s ^ 1 << i]);
        r[s] = max(r[1 << i], r[s ^ 1 << i]);
        c[s] = c[1 << i] + c[s ^ 1 << i];
        for (int i = 0, t = 0; i < M && !f[s]; i ++) {
            if (~s >> i & 1) continue;
            t |= 1 << i;
            f[s] |= f[s ^ 1 << i] && Ka * (r[s] - l[s] + 1) <= Kb * c[s];
            f[s] |= f[t] && f[s ^ t];
        }
    }
    string ans;
    for (int i = 0, j, s = (1 << M) - 1; i < 26; i ++) {
        if (!vis[i]) continue;
        j = vis[i] - 1;
        if (f[s ^ 1 << j]) {
            ans = ans + " " + (char) (i + 'a');
        }
    }
    printf("%d%s\n", ans.length() >> 1, ans.c_str());
    return 0;
}