#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 400000 + 5;

struct Pair {
    int l, r;
    Pair() : l(0), r(0) {}
    Pair(int l_, int r_) : l(l_), r(r_) {}
};
int N, M;
string s[MAX_N];
int a[MAX_N], ab[MAX_N];
vector<Pair> b[MAX_N], f[MAX_N];
int ans;

int main() {
    ios::sync_with_stdio(false);
    cin >> N >> M;
    for (int i = N; i >= 1; i --) {
        cin >> s[i];
        s[i] = ' ' + s[i];
    }
    for (int j = 1; j <= M; j ++) {
        cin >> a[j];
    }

    for (int j = 1; j <= M; j ++) {
        for (int i = 1; i <= N; i ++) {
            if (s[i][j] != '#') continue;
            if (b[j].empty() || i > b[j].back().r + 1) {
                b[j].push_back(Pair(i, i));
            } else {
                b[j].back().r = i;
            }
        }
        if (a[i] == 0) {
            ab[i] = -1;
        } else {
            for (int i = 0, t = a[j]; i < (int) b[j].size(); i ++) {
                int len = b[j][i].r - b[j][i].l + 1;
                if (t <= len) {
                    ab[j] = i;
                    break;
                }
                t -= len;
            }
        }
        f[j].resize(b[j].size());
    }
    ab[0] = ab[M + 1] = -1;

    for (int k = 2; k <= M; k ++) {
        int n0 = (int) b[k - 1].size();
        int n1 = (int) b[k].size();
        for (int i = 0, j = -1; i < n1; i ++) {
            for (; j + 1 < n0 && b[k - 1][j + 1].l <= b[k][i].r; j ++);
            if (j >= 0 && j >= ab[k - 1]) {
                f[k][i].l = f[k - 1][j].
            }
        }
    }





    printf("%d\n", ans);
    return 0;
}