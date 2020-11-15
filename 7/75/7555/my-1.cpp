#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 998244353;

int A, B, Q;
char a[MAX_N], b[MAX_N];
int cnt[26], id[MAX_N];
int f[MAX_N][26];
vector<int> fp[26];

int main() {
    scanf("%s", a);
    A = strlen(a);
    for (int i = 0; i < A; i ++) {
        id[i] = cnt[a[i] - 'a'] ++;
        fp[a[i] - 'a'].push_back(i);
    }
    for (int k = 1; k <= 2; k ++) {
        for (int i = A - 1; i >= 0; i --) {
            int j = i + 1 < A ? i + 1 : 0;
            for (int c = 0; c < 26; c ++) {
                f[i][c] = f[j][c] + 1;
            }
            f[i][a[i] - 'a'] = 0;
        }
    }
    scanf("%d", &Q);
    while (Q --) {
        scanf("%s", b);
        B = strlen(b);
        int pos = 0, len = 0;
        for (int i = 0; i < B; ) {
            int bi = b[i ++];
            int ci = bi == '*' ? A : cnt[bi - 'a'];
            if (!ci) {
                len = -1;
                break;
            }
            len += bi >= 'a' ? f[pos][bi - 'a'] : 0;
            len -= len >= P ? P : 0;
            pos += bi >= 'a' ? f[pos][bi - 'a'] : 0;
            pos -= pos >= A ? A : 0;
            if ('0' <= b[i] && b[i] <= '9') {
                int x = 0, y = 0;
                for (; '0' <= b[i] && b[i] <= '9'; i ++) {
                    y = y * 10 + (b[i] - '0');
                    x = (x * 10ll + (y - 1) / ci) % P;
                    y = (y - 1) % ci + 1;
                }
                len = (len + 1ll * x * A) % P;
                if (bi >= 'a') {
                    y = y - 1 + id[pos];
                    int pos_ = fp[bi - 'a'][y < ci ? y : y - ci];
                    len += pos_ - pos + (y < ci ? 0 : A);
                    pos = pos_;
                } else {
                    len += -- y;
                    pos += y;
                }
                len -= len >= P ? P : 0;
                pos -= pos >= A ? A : 0;
            }
            len ++, len -= len >= P ? P : 0;
            pos ++, pos -= pos >= A ? A : 0;
        }
        printf("%d\n", len);
    }
    return 0;
}