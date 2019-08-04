#include <cstdio>

using namespace std;

const int MAX_N = 50 + 5;
const int MAX_M = 100 + 5;

int n, m;
char a[MAX_M][MAX_N];
int b[MAX_M];
int r[MAX_M];

int counting(char a[]) {
    int c = 0, g = 0, t = 0, ans = 0;
    for (int i = 0; i < n; i ++) {
        if (a[i] == 'A') {
            ans += c + g + t;
        } else if (a[i] == 'C') {
            ans += g + t;
            c ++;
        } else if (a[i] == 'G') {
            ans += t;
            g ++;
        } else {
            t ++;
        }
    }
    return ans;
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i ++) {
        scanf("%s", a[i]);
        b[i] = counting(a[i]);
        r[i] = i;
    }
    for (int i = 2; i <= m; i ++) {
        int rr = r[i], j;
        for (j = i - 1; j >= 1 && b[r[j]] > b[rr]; j --) {
            r[j + 1] = r[j];
        }
        r[j + 1] = rr;
    }
    for (int i = 1; i <= m; i ++) {
        printf("%s\n", a[r[i]]);
    }
    return 0;
}