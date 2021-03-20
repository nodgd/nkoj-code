#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;
const i64 P = 10000000000000013ll;  // 1e16 + 13
const i64 B = 31;

int N, s_top;
char a[MAX_N], b[MAX_N], s[MAX_N];
i64 ah[MAX_N], sh[MAX_N];
map<i64, vector<int> > ap[30];

void solve(int l, int r) {
    if (l > r) return;
    vector<int> &v = ap[a[l] - 'a'][ah[l - 1]];
    for (; b[v.back()]; v.pop_back());
    int i = v.back();
    v.pop_back();
    b[l] = '(', b[i] = ')';
    solve(i + 1, r);
    solve(l + 1, i - 1);
}
int main() {
    scanf("%s", a + 1);
    N = strlen(a + 1);
    for (int i = 1; i <= N; i ++) {
        if (s_top > 0 && a[i] == s[s_top]) {
            s_top --;
        } else {
            s[++ s_top] = a[i];
            sh[s_top] = (sh[s_top - 1] * B + (a[i] - 'a' + 1)) % P;
        }
        ah[i] = sh[s_top];
    }
    if (s_top) {
        printf("-1\n");
        return 0;
    }
    for (int i = 1; i <= N; i ++) {
        ap[a[i] - 'a'][ah[i]].push_back(i);
    }
    solve(1, N);
    printf("%s\n", b + 1);
    return 0;
}