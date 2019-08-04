#include <cstdio>
#include <cstring>

using namespace std;

const int MAX_LEN = 200 + 5;

char s[MAX_LEN];
int comb[30][30];

int solve() {
    int len = strlen(s);
    if (len > 6) {
        return 0;
    }
    for (int i = 1; i < len; i ++) {
        if (s[i - 1] >= s[i]) {
            return 0;
        }
    }
    for (int i = 0; i <= 26; i ++) {
        comb[i][0] = 1;
        comb[i][i] = 1;
        for (int j = 1; j < i; j ++) {
            comb[i][j] = comb[i - 1][j - 1] + comb[i - 1][j];
        }
    }
    int ans = 1;
    for (int i = 1; i < len ; i ++) {
        ans += comb[26][i];
    }
    for (int i = 0; i < len ; i ++) {
        for (int j = i == 0 ? 'a' : s[i - 1] + 1; j < s[i]; j ++) {
            ans += comb['z' - j][len - i - 1];
        }
    }
    return ans;
}

int main() {
    scanf("%s", s);
    printf("%d\n", solve());
    return 0;
}