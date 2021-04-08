#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 4000 + 5;

int T, N;
char a[MAX_N], b[MAX_N];
vector<int> ans;

void reverse_one(int i) {
    if (i < 2 || i > N || (i & 1)) return;
    ans.push_back(i);
    reverse(a + 1, a + i + 1);
}
void solve_one() {
    scanf("%s%s", a + 1, b + 1);
    N = strlen(a + 1);
    int ca[4] = {}, cb[4] = {};
    for (int i = 2; i <= N; i += 2) {
        ca[a[i - 1] - '0' << 1 | a[i] - '0'] ++;
        cb[b[i - 1] - '0' << 1 | b[i] - '0'] ++;
    }
    if (ca[0] != cb[0] || ca[3] != cb[3]) {
        printf("-1\n");
        return;
    }
    int ok = ca[1] == cb[2], rev_at_last = 0;
    if (!ok) {
        int ta[4] = {}, tb[4] = {};
        for (int i = 2; i <= N; i += 2) {
            ta[a[i - 1] - '0' << 1 | a[i] - '0'] ++;
            tb[b[i - 1] - '0' << 1 | b[i] - '0'] ++;
            if (ca[1] - ta[1] + ta[2] == cb[2]) {
                reverse_one(i);
                ok = 1;
                break;
            }
        }
    }
    if (!ok) {
        int ta[4] = {}, tb[4] = {};
        for (int i = 2; i <= N; i += 2) {
            ta[a[i - 1] - '0' << 1 | a[i] - '0'] ++;
            tb[b[i - 1] - '0' << 1 | b[i] - '0'] ++;
            if (cb[1] - tb[1] + tb[2] == ca[2]) {
                reverse(b + 1, b + 1 + i);
                rev_at_last = i;
                ok = 1;
                break;
            }
        }
    }
    assert(ok);
    for (int i = 2; i <= N; i += 2) {
        for (int j = i; j <= N; j += 2) {
            if (a[j - 1] == b[N - i + 2] && a[j] == b[N - i + 1]) {
                reverse_one(j - 2);
                reverse_one(j);
                break;
            }
        }
    }
    if (rev_at_last) {
        ans.push_back(rev_at_last);
    }
    int n = ans.size();
    printf("%d\n", n);
    for (int i = 0; i < n; i ++) {
        printf("%d%s", ans[i], i + 1 < n ? " " : "");
    }
    printf("\n");
}

int main() {
    scanf("%d", &T);
    for (; T --; ) {
        solve_one();
        memset(a, 0, sizeof(char) * (N + 1));
        memset(b, 0, sizeof(char) * (N + 1));
        ans.clear();
    }
    return 0;
}