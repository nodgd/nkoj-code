#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q, Ty, ans;
char str[MAX_N];

int query(int l, int r) {
    int res = 0;
    for (int y = r; y > l; y --) {
        for (int x = y - 1, k = 0; x >= l; x --) {
            for (k = 0; x - k >= l && str[x - k] == str[y - k]; k ++);
            res = max(res, k);
        }
    }
    return res;
}
int main() {
    scanf("%s%d%d", str + 1, &Q, &Ty);
    // scanf("%s%d", str + 1, &Q), Ty = 1;
    N = strlen(str + 1);
    for (int i = 1; i <= Q; i ++) {
        int op, l, r;
        char ch[5];
        scanf("%d", &op);
        if (op == 1) {
            scanf("%s", str + ++ N);
            str[N] = (str[N] - 'a' + ans * Ty) % 26 + 'a';
        } else {
            scanf("%d%d", &l, &r);
            l = (l - 1 + ans * Ty) % N + 1;
            r = (r - 1 + ans * Ty) % N + 1;
            ans = query(l, r);
            printf("%d\n", ans);
        }
    }
    return 0;
}